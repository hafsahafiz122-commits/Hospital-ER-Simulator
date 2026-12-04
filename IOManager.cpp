#include "IOManager.h"

#include <algorithm>
#include <sstream>
#include <istream>
#include <ostream>
#include <string>
#include <vector>
#include <cctype>

// Read next non-empty, non-comment line
bool getNextDataLine(std::istream& in, std::string& line) {
    while (std::getline(in, line)) {
        std::size_t pos = line.find_first_not_of(" \t\r\n");

        if (pos == std::string::npos)
            continue;

        if (line[pos] == '#')
            continue;

        return true;
    }

    return false;
}

// Check that a line has no extra values
bool hasNoExtraData(std::istringstream& ss) {
    std::string extra;
    return !(ss >> extra);
}

// Convert patient status to text
std::string statusToString(PatientStatus status) {
    switch (status) {
        case PatientStatus::Waiting_Triage:
            return "Waiting_Triage";

        case PatientStatus::In_Triage:
            return "In_Triage";

        case PatientStatus::Waiting_Bay:
            return "Waiting_Bay";

        case PatientStatus::In_Treatment:
            return "In_Treatment";

        case PatientStatus::In_Diagnostics:
            return "In_Diagnostics";

        case PatientStatus::Discharged:
            return "Discharged";

        case PatientStatus::Left_LWBS:
            return "Left_LWBS";
    }

    return "Unknown";
}

// Read simulation input
bool IOManager::readInput(
    std::istream& in,
    SimulationConfig& config,
    std::vector<InputEvent>& events) {

    std::string line;

    // Read resource configuration
    if (!getNextDataLine(in, line))
        return false;

    std::istringstream firstLine(line);

    if (!(firstLine >> config.N_Resus
                    >> config.N_Acute
                    >> config.N_FastTrack
                    >> config.N_Nurses
                    >> config.N_Physicians))
        return false;

    if (!hasNoExtraData(firstLine))
        return false;

    // Read simulation settings
    if (!getNextDataLine(in, line))
        return false;

    std::istringstream secondLine(line);

    if (!(secondLine >> config.EscalationThreshold
                     >> config.BreakInterval
                     >> config.BreakDuration))
        return false;

    if (!hasNoExtraData(secondLine))
        return false;

    // Validate configuration
    if (config.N_Resus < 0 ||
        config.N_Acute < 0 ||
        config.N_FastTrack < 0 ||
        config.N_Nurses < 0 ||
        config.N_Physicians < 0 ||
        config.EscalationThreshold < 0 ||
        config.BreakInterval < 0 ||
        config.BreakDuration < 0)
        return false;

    // Read number of events
    if (!getNextDataLine(in, line))
        return false;

    std::istringstream countLine(line);
    int M;

    if (!(countLine >> M) || M < 0)
        return false;

    if (!hasNoExtraData(countLine))
        return false;

    events.clear();

    // Read events
    for (int i = 0; i < M; i++) {
        if (!getNextDataLine(in, line))
            return false;

        std::istringstream eventLine(line);
        InputEvent event{};

        if (!(eventLine >> event.type
                        >> event.timestamp
                        >> event.PID))
            return false;

        if (event.timestamp < 1 || event.PID <= 0)
            return false;

        if (event.type == 'A') {
            std::string zoneName;

            if (!(eventLine >> event.ESI
                            >> zoneName
                            >> event.MaxWait
                            >> event.TD))
                return false;

            if (event.ESI < 1 || event.ESI > 5 ||
                event.MaxWait < 0 ||
                event.TD < 0)
                return false;

            if (zoneName == "RESUS")
                event.zone = Zone::RESUS;
            else if (zoneName == "ACUTE")
                event.zone = Zone::ACUTE;
            else if (zoneName == "FAST" ||
                     zoneName == "FAST_TRACK" ||
                     zoneName == "FASTTRACK")
                event.zone = Zone::FAST;
            else
                return false;
        }
        else if (event.type == 'D') {
            if (!(eventLine >> event.TestDuration))
                return false;

            if (event.TestDuration < 0)
                return false;
        }
        else if (event.type == 'L') {
            // No additional data required.
        }
        else {
            return false;
        }

        if (!hasNoExtraData(eventLine))
            return false;

        events.push_back(event);
    }

    return true;
}

// Write simulation output
bool IOManager::writeOutput(
    std::ostream& out,
    const std::vector<Patient*>& patients) {

    std::vector<Patient*> sortedPatients;

    for (Patient* patient : patients) {
        if (patient != nullptr && patient->getDT() >= 0)
            sortedPatients.push_back(patient);
    }

    std::sort(
        sortedPatients.begin(),
        sortedPatients.end(),
        [](const Patient* a, const Patient* b) {
            if (a->getDT() != b->getDT())
                return a->getDT() < b->getDT();

            return a->getPID() < b->getPID();
        }
    );

    for (const Patient* patient : sortedPatients) {
        int waitingTime;

        if (patient->getBT() >= 0)
            waitingTime = patient->getBT() - patient->getAT();
        else
            waitingTime = patient->getDT() - patient->getAT();

        out << patient->getDT() << " "
            << patient->getPID() << " "
            << patient->getInitialESI() << " "
            << patient->getAT() << " "
            << waitingTime << " "
            << patient->getST() << " "
            << statusToString(patient->getStatus())
            << '\n';
    }

    return static_cast<bool>(out);
}
