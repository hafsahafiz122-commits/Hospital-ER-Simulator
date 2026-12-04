#ifndef CLINICIAN_H
#define CLINICIAN_H

#include "Enums.h"

class Patient;

class Clinician {
private:
    int ID;
    ClinicianRole role;
    ClinicianStatus status;

    Patient* assignedPatient;

    int BreakInterval;
    int BreakDuration;
    int consecutivePatients;
    int remainingBreakTime;

public:
    Clinician(int id, ClinicianRole clinicianRole,
              int breakInterval, int breakDuration);

    int getID() const;
    ClinicianRole getRole() const;
    ClinicianStatus getStatus() const;

    Patient* getAssignedPatient() const;

    int getConsecutivePatients() const;
    int getRemainingBreakTime() const;

    void setStatus(ClinicianStatus newStatus);
    void assignPatient(Patient* patient);
    void releasePatient();

    bool needsBreak() const;
    void startBreak();
    void decreaseBreakTime();
};

#endif
