#pragma once
#include <string>
#include "PatientCore.h"

class MedLicense {
public:
    std::string number;
    int expireYear = 2028;
    int category = 1;

    bool isValid(int year) const { return !number.empty() && year <= expireYear; }
    double bonusRate() const { return 1.0 + 0.1 * category; }
};

class Staff {
public:
    std::string id;
    std::string name;
    double salary = 1000.0;
    bool busy = false;
    MedLicense license;

    double totalSalary() const { return salary * license.bonusRate(); }
    void setBusy(bool state) { busy = state; }
};

class WorkShift {
public:
    std::string staffId;
    std::string day;
    int startHour = 8;
    int endHour = 16;

    bool isValid() const { return startHour >= 0 && endHour <= 24 && startHour < endHour; }
    int duration() const { return isValid() ? endHour - startHour : 0; }
    bool overlaps(const WorkShift& other) const {
        return day == other.day && startHour < other.endHour && other.startHour < endHour;
    }
    void extend(int hours) {
        if (hours <= 0) throw TimeConflictException("Bad shift extension");
        if (endHour + hours > 24) throw TimeConflictException("Shift exceeds 24 hours");
        endHour += hours;
    }
    bool belongsTo(const Staff& s) const { return s.id == staffId; }
};

class Doctor : public Staff {
public:
    std::string specialty;
    int maxPatients = 15;
    int todayPatients = 0;

    void takePatient() {
        if (busy || todayPatients >= maxPatients) throw DoctorBusyException();
        todayPatients++;
    }
    int freeSlots() const { return maxPatients > todayPatients ? maxPatients - todayPatients : 0; }
};

class Surgeon : public Doctor {
public:
    int operationsCount = 0;
    bool sterileReady = true;

    void doOperation(const Patient& p) {
        if (!sterileReady) throw HygieneErrorException();
        if (p.hasAllergy("Latex")) throw AllergyRiskException();
        operationsCount++;
    }
};

class Nurse : public Staff {
public:
    int proceduresDone = 0;
    bool canDoIV = true;

    void giveInjection(const Patient& p, const std::string& drug, bool iv) {
        if (p.hasAllergy(drug)) throw AllergyRiskException();
        if (iv && !canDoIV) throw BadPrescriptionException();
        proceduresDone++;
    }
};