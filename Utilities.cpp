

#include "Utilities.h"
#include <stdexcept>

namespace seneca {
    std::string Utilities::m_delimiter = "|";

    Utilities::Utilities() : m_widthField(1) {}

    void Utilities::setFieldWidth(size_t newWidth) {
        m_widthField = newWidth;
    }

    size_t Utilities::getFieldWidth() const {
        return m_widthField;
    }

    std::string Utilities::extractToken(const std::string& str, size_t& next_pos, bool& more) {

        std::string token;

        if (next_pos >= str.size()) {
            more = false;
            return "";
        }

        size_t location = str.find(m_delimiter, next_pos);

        if (location == std::string::npos) {
            token = str.substr(next_pos);
            next_pos = str.size();
        }
        else {
            token = str.substr(next_pos, location - next_pos);
            next_pos = location + 1;
        }

        auto trim = [](std::string& s) {
            s.erase(0, s.find_first_not_of(' '));
            s.erase(s.find_last_not_of(' ') + 1);
            };
        trim(token);

        if (token.empty()) {
            more = false;
            throw std::invalid_argument("Error: Empty token encountered.");
        }

        more = (next_pos < str.size());

        if (token.size() > m_widthField) {
            m_widthField = token.size();
        }

        return token;
    }

    void Utilities::setDelimiter(char newDelimiter) {
        m_delimiter = std::string(1, newDelimiter);
    }

    char Utilities::getDelimiter() {
        return m_delimiter[0];
    }
}
