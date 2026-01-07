#include "api/RequestParser.h"

#include <regex>
#include <stdexcept>

namespace api {

RequestParser::ParsedRequest RequestParser::parse(const std::string& json) {
    ParsedRequest result;

    try {
        // -----------------------------
        // Basic JSON parsing via regex
        // (Educational purpose only)
        // -----------------------------

        std::regex rowsRegex(R"REGEX("rows"\s*:\s*(\d+))REGEX");
        std::regex colsRegex(R"REGEX("cols"\s*:\s*(\d+))REGEX");
        std::regex algorithmRegex(R"REGEX("algorithm"\s*:\s*"([^"]+)")REGEX");

        std::smatch match;
        int rows = 0;
        int cols = 0;
        std::string algorithm;

        if (std::regex_search(json, match, rowsRegex)) {
            rows = std::stoi(match[1]);
        }
        if (std::regex_search(json, match, colsRegex)) {
            cols = std::stoi(match[1]);
        }
        if (std::regex_search(json, match, algorithmRegex)) {
            algorithm = match[1];
        }

        if (rows <= 0 || cols <= 0) {
            result.error = "Invalid grid dimensions";
            return result;
        }

        if (algorithm != "BFS" && algorithm != "DIJKSTRA" && algorithm != "A_STAR") {
            result.error = "Invalid algorithm (BFS, DIJKSTRA, A_STAR)";
            return result;
        }

        // -----------------------------
        // Create grid
        // -----------------------------
        auto grid = std::make_shared<domain::Grid>(rows, cols);

        // -----------------------------
        // Parse start cell
        // -----------------------------
        std::regex startRegex(
            R"REGEX("start"\s*:\s*\{\s*"row"\s*:\s*(\d+)\s*,\s*"col"\s*:\s*(\d+)\s*\})REGEX"
        );

        if (std::regex_search(json, match, startRegex)) {
            int r = std::stoi(match[1]);
            int c = std::stoi(match[2]);
            grid->setCellType(r, c, domain::CellType::START);
        }

        // -----------------------------
        // Parse end cell
        // -----------------------------
        std::regex endRegex(
            R"REGEX("end"\s*:\s*\{\s*"row"\s*:\s*(\d+)\s*,\s*"col"\s*:\s*(\d+)\s*\})REGEX"
        );

        if (std::regex_search(json, match, endRegex)) {
            int r = std::stoi(match[1]);
            int c = std::stoi(match[2]);
            grid->setCellType(r, c, domain::CellType::END);
        }

        // -----------------------------
        // Parse walls
        // -----------------------------
        std::regex cellsRegex(R"REGEX("cells"\s*:\s*\[(.*?)\])REGEX");

        if (std::regex_search(json, match, cellsRegex)) {
            std::string cellsBlock = match[1];

            std::regex cellRegex(
                R"REGEX(\{\s*"row"\s*:\s*(\d+)\s*,\s*"col"\s*:\s*(\d+)\s*,\s*"type"\s*:\s*"([^"]+)"\s*\})REGEX"
            );

            std::sregex_iterator it(cellsBlock.begin(), cellsBlock.end(), cellRegex);
            std::sregex_iterator end;

            for (; it != end; ++it) {
                int r = std::stoi((*it)[1]);
                int c = std::stoi((*it)[2]);
                std::string type = (*it)[3];

                if (type == "WALL") {
                    grid->setCellType(r, c, domain::CellType::WALL);
                }
            }
        }

        // -----------------------------
        // Success
        // -----------------------------
        result.grid = grid;
        result.algorithm = algorithm;
        result.valid = true;
    }
    catch (const std::exception& e) {
        result.error = std::string("Parse error: ") + e.what();
    }

    return result;
}

} // namespace api
