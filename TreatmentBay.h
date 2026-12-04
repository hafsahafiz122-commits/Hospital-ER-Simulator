#ifndef TREATMENTBAY_H
#define TREATMENTBAY_H

#include "Enums.h"

class Patient;

class TreatmentBay {
private:
    int ID;
    Zone zone;
    BayStatus status;
    Patient* assignedPatient;
    int remainingTime;

public:
    TreatmentBay(int id, Zone bayZone);

    int getID() const;
    Zone getZone() const;
    BayStatus getStatus() const;
    Patient* getAssignedPatient() const;
    int getRemainingTime() const;

    void setStatus(BayStatus newStatus);
    void assignPatient(Patient* patient);
    void releasePatient();
    void setRemainingTime(int time);
};

#endif
