#include "Patient.h"

Patient::Patient(int id, int arrivalTime, int esi,
                 Zone patientZone, int maxWait,
                 int treatmentDuration)
    : PID(id),
      AT(arrivalTime),
      TT(-1),
      BT(-1),
      DT(-1),
      initialESI(esi),
      currentESI(esi),
      zone(patientZone),
      MaxWait(maxWait),
      TD(treatmentDuration),
      ST(0),
      PriorityScore(0.0),
      status(PatientStatus::Waiting_Triage),
      remainingTreatmentTime(treatmentDuration),
      remainingDiagnosticTime(0) {
}

// Getters

int Patient::getPID() const {
    return PID;
}

int Patient::getAT() const {
    return AT;
}

int Patient::getTT() const {
    return TT;
}

int Patient::getBT() const {
    return BT;
}

int Patient::getDT() const {
    return DT;
}

int Patient::getInitialESI() const {
    return initialESI;
}

int Patient::getCurrentESI() const {
    return currentESI;
}

Zone Patient::getZone() const {
    return zone;
}

int Patient::getMaxWait() const {
    return MaxWait;
}

int Patient::getTD() const {
    return TD;
}

int Patient::getST() const {
    return ST;
}

double Patient::getPriorityScore() const {
    return PriorityScore;
}

PatientStatus Patient::getStatus() const {
    return status;
}

int Patient::getRemainingTreatmentTime() const {
    return remainingTreatmentTime;
}

int Patient::getRemainingDiagnosticTime() const {
    return remainingDiagnosticTime;
}

// Setters

void Patient::setTT(int time) {
    TT = time;
}

void Patient::setBT(int time) {
    BT = time;
}

void Patient::setDT(int time) {
    DT = time;
}

void Patient::setCurrentESI(int esi) {
    if (esi >= 1 && esi <= 5) {
        currentESI = esi;
    }
}

void Patient::setST(int time) {
    if (time >= 0) {
        ST = time;
    }
}

void Patient::setPriorityScore(double score) {
    PriorityScore = score;
}

void Patient::setStatus(PatientStatus newStatus) {
    status = newStatus;
}

void Patient::setRemainingTreatmentTime(int time) {
    if (time >= 0) {
        remainingTreatmentTime = time;
    }
}

void Patient::setRemainingDiagnosticTime(int time) {
    if (time >= 0) {
        remainingDiagnosticTime = time;
    }
}
