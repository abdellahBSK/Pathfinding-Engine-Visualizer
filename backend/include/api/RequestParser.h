#pragma once

#include <string>
#include <memory>
#include <vector>

#include "domain/Grid.h"

namespace api {

class RequestParser {
public:
    struct ParsedRequest {
        bool valid = false;
        std::string error;
        std::string algorithm;
        std::shared_ptr<domain::Grid> grid;
    };

    static ParsedRequest parse(const std::string& json);
};

} // namespace api
