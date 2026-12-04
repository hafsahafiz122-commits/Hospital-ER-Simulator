#ifndef IOMANAGER_H
#define IOMANAGER_H

#include "Enums.h"
#include "Patient.h"

#include <vector>
#include <string>
#include <iosfwd>

struct InputEvent {
    char type;
    int timestamp;
    int PID;

    int ESI;
    Zone zone;
    int MaxWait;
    int TD;

    int TestDuration;
};

struct SimulationConfig {
    int N_Resus;
    int N_Acute;
    int N_FastTrack;
    int N_Nurses;
    int N_Physicians;

    int EscalationThreshold;
    int BreakInterval;
    int BreakDuration;
};

class IOManager {
public:
    bool readInput(std::istream& in,
                   SimulationConfig& config,
                   std::vector<InputEvent>& events);

    bool writeOutput(std::ostream& out,
                     const std::vector<Patient*>& patients);
};

#endif
