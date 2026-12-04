#include "TreatmentBay.h"
#include "Patient.h"

TreatmentBay::TreatmentBay(int id, Zone bayZone)
    : ID(id),
      zone(bayZone),
      status(BayStatus::Free),
      assignedPatient(nullptr),
      remainingTime(0) {
}

int TreatmentBay::getID() const {
    return ID;
}

Zone TreatmentBay::getZone() const {
    return zone;
}

BayStatus TreatmentBay::getStatus() const {
    return status;
}

Patient* TreatmentBay::getAssignedPatient() const {
    return assignedPatient;
}

int TreatmentBay::getRemainingTime() const {
    return remainingTime;
}

void TreatmentBay::setStatus(BayStatus newStatus) {
    status = newStatus;
}

void TreatmentBay::assignPatient(Patient* patient) {
    assignedPatient = patient;
    status = (patient != nullptr)
        ? BayStatus::Occupied
        : BayStatus::Free;
}

void TreatmentBay::releasePatient() {
    assignedPatient = nullptr;
    remainingTime = 0;
    status = BayStatus::Cleaning;
}

void TreatmentBay::setRemainingTime(int time) {
    remainingTime = time;
}
