#ifndef ENUMS_H
#define ENUMS_H

enum class Zone {
    RESUS,
    ACUTE,
    FAST
};

enum class BayStatus {
    Free,
    Occupied,
    Cleaning
};

enum class ClinicianRole {
    TriageNurse,
    Physician
};

enum class ClinicianStatus {
    Available,
    Busy,
    On_Break
};

enum class PatientStatus {
    Waiting_Triage,
    In_Triage,
    Waiting_Bay,
    In_Treatment,
    In_Diagnostics,
    Discharged,
    Left_LWBS
};

enum class EventType {
    Arrival,
    Diagnostic,
    Leave
};

#endif
