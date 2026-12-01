#pragma once
#include <string>
#include <vector>
#include "PatientCore.h"

class Medicine {
public:
    std::string code;
    std::string title;
    double price = 10.0;
    bool prescriptionOnly = false;

    double costFor(int qty) const {
        if (qty <= 0) throw BadPrescriptionException();
        return price * qty;
    }
};

class DrugStock {
public:
    Medicine medicine;
    int amount = 50;
    int minAmount = 10;

    bool isLow() const { return amount <= minAmount; }
    void takeDrug(int qty) {
        if (qty <= 0 || amount < qty) throw NoMedicineStockException();
        amount -= qty;
    }
    void addDrug(int qty) {
        if (qty <= 0) throw NoMedicineStockException("Bad quantity to add");
        amount += qty;
    }
};

class DrugInteraction {
public:
    std::string drugA;
    std::string drugB;
    int severity = 1; // 1..5

    bool involves(const std::string& drug) const { return drug == drugA || drug == drugB; }
    bool isDangerous() const { return severity >= 4; }
    bool matches(const std::string& a, const std::string& b) const {
        return (a == drugA && b == drugB) || (a == drugB && b == drugA);
    }
    void verify(const std::vector<std::string>& prescribed) const {
        bool hasA = false;
        bool hasB = false;
        for (const auto& d : prescribed) {
            if (d == drugA) hasA = true;
            if (d == drugB) hasB = true;
        }
        if (hasA && hasB && isDangerous()) throw DrugConflictException();
    }
};

class Prescription {
public:
    std::string id;
    Patient patient;
    Medicine medicine;
    int packs = 1;

    void verifyForPatient() const {
        patient.checkValid();
        if (patient.hasAllergy(medicine.title)) throw AllergyRiskException();
        if (packs <= 0) throw BadPrescriptionException();
    }
    void checkInteractions(const std::vector<DrugInteraction>& interactions,
                           const std::vector<std::string>& otherDrugs) const {
        std::vector<std::string> taken = otherDrugs;
        taken.push_back(medicine.title);
        for (const auto& inter : interactions) {
            inter.verify(taken);
        }
    }
};

class DrugSupplier {
public:
    std::string name;
    std::string phone;
    bool reliable = true;

    void supplyStock(DrugStock& stock, int qty) {
        if (!reliable) throw InsuranceDeniedException("Supplier unreliable");
        stock.addDrug(qty);
    }
};