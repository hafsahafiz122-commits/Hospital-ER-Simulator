#include "Clinician.h"
#include "Patient.h"

Clinician::Clinician(int id, ClinicianRole clinicianRole,
                     int breakInterval, int breakDuration)
    : ID(id),
      role(clinicianRole),
      status(ClinicianStatus::Available),
      assignedPatient(nullptr),
      BreakInterval(breakInterval),
      BreakDuration(breakDuration),
      consecutivePatients(0),
      remainingBreakTime(0) {
}

int Clinician::getID() const {
    return ID;
}

ClinicianRole Clinician::getRole() const {
    return role;
}

ClinicianStatus Clinician::getStatus() const {
    return status;
}

Patient* Clinician::getAssignedPatient() const {
    return assignedPatient;
}

int Clinician::getConsecutivePatients() const {
    return consecutivePatients;
}

int Clinician::getRemainingBreakTime() const {
    return remainingBreakTime;
}

void Clinician::setStatus(ClinicianStatus newStatus) {
    status = newStatus;
}

void Clinician::assignPatient(Patient* patient) {
    assignedPatient = patient;
    if (patient != nullptr) {
        status = ClinicianStatus::Busy;
    }
}

void Clinician::releasePatient() {
    assignedPatient = nullptr;
    consecutivePatients++;

    if (needsBreak()) {
        startBreak();
    } else {
        status = ClinicianStatus::Available;
    }
}

bool Clinician::needsBreak() const {
    return BreakInterval > 0 &&
           consecutivePatients >= BreakInterval;
}

void Clinician::startBreak() {
    status = ClinicianStatus::On_Break;
    remainingBreakTime = BreakDuration;
    consecutivePatients = 0;
}

void Clinician::decreaseBreakTime() {
    if (status == ClinicianStatus::On_Break &&
        remainingBreakTime > 0) {

        remainingBreakTime--;

        if (remainingBreakTime == 0) {
            status = ClinicianStatus::Available;
        }
    }
}
