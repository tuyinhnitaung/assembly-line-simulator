

#include "Station.h"
#include "Utilities.h"
#include <iostream>
#include <iomanip>

namespace seneca {
    size_t Station::m_widthField = 0;
    size_t Station::id_generator = 0;

    Station::Station(const std::string& record) {
        Utilities myUtil;
        size_t next_pos = 0;
        bool more = true;

        m_id = ++id_generator;

        if (record.empty()) {
            m_itemName = "";
            m_nextSerialNumber = 0;
            m_quantity = 0;
            m_description = "";
        }
        else {
            m_itemName = myUtil.extractToken(record, next_pos, more);
            if (more) m_nextSerialNumber = std::stoi(myUtil.extractToken(record, next_pos, more));
            if (more) m_quantity = std::stoi(myUtil.extractToken(record, next_pos, more));
            if (more) m_description = myUtil.extractToken(record, next_pos, more);

            if (m_itemName.length() > m_widthField) {
                m_widthField = m_itemName.length();
            }
        }
    }

    const std::string& Station::getItemName() const {
        return m_itemName;
    }

    size_t Station::getNextSerialNumber() {
        return m_nextSerialNumber++;
    }

    size_t Station::getQuantity() const {
        return m_quantity;
    }

    void Station::updateQuantity() {
        if (m_quantity > 0) {
            --m_quantity;
        }
    }

    void Station::display(std::ostream& os, bool full) const {
        os << std::setw(3) << std::setfill('0') << std::right << m_id
            << " | " << std::setw(m_widthField) << std::left << std::setfill(' ') << m_itemName
            << " | " << std::setw(6) << std::right << std::setfill('0') << m_nextSerialNumber << " | ";

        if (full)
        {
            os << std::setw(4) << std::right << std::setfill(' ') << m_quantity << " | " << m_description;
        }
        os << std::endl;
    }
}


