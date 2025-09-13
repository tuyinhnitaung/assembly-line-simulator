#include "LineManager.h"
#include <fstream>
#include <stdexcept>
#include <iostream>

namespace seneca {

    LineManager::LineManager(const std::string& file, const std::vector<Workstation*>& stations) : m_cntCustomerOrder(0), m_firstStation(nullptr) {
        std::ifstream inputFile(file);
        std::string line;
        m_cntCustomerOrder = g_pending.size(); 

        while (std::getline(inputFile, line)) {
            char delimiter = '|';
            size_t delimiterPos = line.find(delimiter);
            std::string firstStationName = line.substr(0, delimiterPos);

            for (Workstation* station : stations) {
                if (station->getItemName() == firstStationName) {
                    m_firstStation = station;
                    break;
                }
            }

            if (m_firstStation) {
                m_activeLine.push_back(m_firstStation);
            }
        }

        inputFile.clear();
        inputFile.seekg(0);

        while (std::getline(inputFile, line)) {
            char delimiter = '|';
            size_t delimiterPos = line.find(delimiter);

            if (delimiterPos != std::string::npos) {
                std::string firstStationName = line.substr(0, delimiterPos);
                std::string secondStationName = line.substr(delimiterPos + 1);

                Workstation* secondStation = nullptr;

                for (Workstation* station : m_activeLine) {
                    if (station->getItemName() == firstStationName) {
                        m_firstStation = station;
                    }
                    if (station->getItemName() == secondStationName) {
                        secondStation = station;
                    }
                }

                if (m_firstStation && secondStation) {
                    m_firstStation->setNextStation(secondStation);
                }
            }
            else {
                std::string lastStationName = line;
                Workstation* lastStation = nullptr;
                for (Workstation* station : m_activeLine) {
                    if (station->getItemName() == lastStationName) {
                        lastStation = station;
                        break;
                    }
                }

                if (lastStation) {
                    lastStation->setNextStation(nullptr);
                }
            }
        }
    }



    void LineManager::reorderStations() {
        std::vector<Workstation*> reorderedLine;
        for (Workstation* st : m_activeLine) {
            bool isStartSt = true;
            for (Workstation* otherStation : m_activeLine) {
                if (otherStation->getNextStation() == st) {
                    isStartSt = false;
                    break;
                }
            }
            if (isStartSt) {
                m_firstStation = st;
                break;
            }
        }
       
        Workstation* currentStation = m_firstStation;
        while (currentStation) {
            reorderedLine.push_back(currentStation);
            currentStation = currentStation->getNextStation();
        }

        m_activeLine = reorderedLine;
        m_firstStation = m_activeLine.front();
    }

    bool LineManager::run(std::ostream& os) {
        static size_t iteration = 1;
        os << "Line Manager Iteration: " << iteration++ << std::endl;

        if (!g_pending.empty()) {
            *m_firstStation += std::move(g_pending.front());
            g_pending.pop_front();
        }
        for (auto& station : m_activeLine) {
            station->fill(os);
        }
        for (auto& station : m_activeLine) {
            station->attemptToMoveOrder();
        }
        size_t totalCompletedAndIncomplete = g_completed.size() + g_incomplete.size();
        return totalCompletedAndIncomplete == m_cntCustomerOrder;

    }

    void LineManager::display(std::ostream& os) const {
        for (auto& station : m_activeLine) {
            station->display(os); 
        }
    }
}