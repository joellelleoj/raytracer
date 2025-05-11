#ifndef ALGORITHM_HPP
#define ALGORITHM_HPP

#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <cctype>

namespace algorithm {

    // Checks if a string starts with a given prefix
    inline bool startsWith(const std::string& str, const std::string& prefix) {
        return str.rfind(prefix, 0) == 0;
    }

    // Splits a string by a given delimiter character
    inline std::vector<std::string> split(const std::string& str, char delimiter = ' ') {
        std::vector<std::string> tokens;
        std::stringstream ss(str);
        std::string segment;
        while (std::getline(ss, segment, delimiter)) {
            if (!segment.empty()) tokens.push_back(segment);
        }
        return tokens;
    }

    // Trims leading and trailing whitespace
    inline std::string trim(const std::string& s) {
        const auto start = s.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) return "";

        const auto end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }

    // Gets the first word (command) of a line
    inline std::string firstToken(const std::string& line) {
        auto trimmed = trim(line);
        auto pos = trimmed.find_first_of(" \t");
        return trimmed.substr(0, pos);
    }

    // Returns the rest of the line after the first token
    inline std::string tail(const std::string& line) {
        auto pos = line.find_first_of(" \t");
        if (pos == std::string::npos) return "";
        return trim(line.substr(pos));
    }
    
    // Splits a string by spaces, respecting quoted strings
    inline std::vector<std::string> splitBySpacesRespectingQuotes(const std::string& input) {
        std::vector<std::string> result;
        std::istringstream stream(input);
        std::string token;
        bool insideQuote = false;
        std::string current;

        char ch;
        while (stream.get(ch)) {
            if (ch == '\"') {
                insideQuote = !insideQuote;
                if (!insideQuote && !current.empty()) {
                    result.push_back(current);
                    current.clear();
                }
                continue;
            }

            if (std::isspace(ch) && !insideQuote) {
                if (!current.empty()) {
                    result.push_back(current);
                    current.clear();
                }
            } else {
                current += ch;
            }
        }
        if (!current.empty()) result.push_back(current);
        return result;
    }

    // Parses a float list like "0.2 0.3 0.5" or "1" into up to 3 floats (for Kd, Ka, Tf, etc.)
    inline std::vector<float> parseFloatList(const std::string& line, size_t maxCount = 3) {
        std::vector<float> result;
        std::istringstream stream(line);
        float value;
        while (stream >> value) {
            result.push_back(value);
            if (result.size() == maxCount) break;
        }
        return result;
    }

}

#endif 