#include "api/RequestParser.h"
#include <nlohmann/json.hpp>
#include <iostream>

namespace api {

using json = nlohmann::json;

RequestParser::ParsedRequest RequestParser::parse(const std::string& jsonString) {
    ParsedRequest result;

    try {
        auto j = json::parse(jsonString);

        // Required fields
        if (!j.contains("rows") || !j.contains("cols") || !j.contains("algorithm")) {
            result.error = "Missing required fields (rows, cols, algorithm)";
            return result;
        }

        int rows = j["rows"];
        int cols = j["cols"];
        std::string algorithm = j["algorithm"];

        if (rows <= 0 || cols <= 0) {
            result.error = "Invalid grid dimensions";
            return result;
        }

        if (algorithm != "BFS" && algorithm != "DIJKSTRA" && algorithm != "A_STAR") {
            result.error = "Invalid algorithm (BFS, DIJKSTRA, A_STAR)";
            return result;
        }

        result.algorithm = algorithm;
        result.grid = std::make_shared<domain::Grid>(rows, cols);

        // Optional: Start cell
        if (j.contains("start")) {
            int r = j["start"]["row"];
            int c = j["start"]["col"];
            result.grid->setCellType(r, c, domain::CellType::START);
        }

        // Optional: End cell
        if (j.contains("end")) {
            int r = j["end"]["row"];
            int c = j["end"]["col"];
            result.grid->setCellType(r, c, domain::CellType::END);
        }

        // Optional: Walls
        if (j.contains("cells") && j["cells"].is_array()) {
            for (const auto& cell : j["cells"]) {
                int r = cell["row"];
                int c = cell["col"];
                std::string type = cell["type"];
                
                if (type == "WALL") {
                    result.grid->setCellType(r, c, domain::CellType::WALL);
                }
            }
        }

        result.valid = true;
    }
    catch (const json::exception& e) {
        result.error = std::string("JSON parse error: ") + e.what();
    }
    catch (const std::exception& e) {
        result.error = std::string("Error: ") + e.what();
    }

    return result;
}

} // namespace api
