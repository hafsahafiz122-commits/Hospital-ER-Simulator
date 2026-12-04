#ifndef PATIENT_H
#define PATIENT_H

#include "Enums.h"

class Patient {
private:
    int PID;

    // Patient timestamps
    int AT;
    int TT;
    int BT;
    int DT;

    // Acuity information
    int initialESI;
    int currentESI;

    // Patient information
    Zone zone;
    int MaxWait;
    int TD;
    int ST;

    // Priority and status
    double PriorityScore;
    PatientStatus status;

    // Remaining durations
    int remainingTreatmentTime;
    int remainingDiagnosticTime;

public:
    Patient(int id, int arrivalTime, int esi,
            Zone patientZone, int maxWait,
            int treatmentDuration);

    // Getters
    int getPID() const;
    int getAT() const;
    int getTT() const;
    int getBT() const;
    int getDT() const;

    int getInitialESI() const;
    int getCurrentESI() const;

    Zone getZone() const;
    int getMaxWait() const;
    int getTD() const;
    int getST() const;

    double getPriorityScore() const;
    PatientStatus getStatus() const;

    int getRemainingTreatmentTime() const;
    int getRemainingDiagnosticTime() const;

    // Setters
    void setTT(int time);
    void setBT(int time);
    void setDT(int time);

    void setCurrentESI(int esi);
    void setST(int time);
    void setPriorityScore(double score);
    void setStatus(PatientStatus newStatus);

    void setRemainingTreatmentTime(int time);
    void setRemainingDiagnosticTime(int time);
};

#endif
