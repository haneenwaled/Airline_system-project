#include <iostream>
#include "aircraft.h"
Aircraft::Aircraft(const std::string& id, const std::string& mod, const std::string& manu,
                   int economy, int business, int firstClass)
    : aircraftId(id), model(mod), manufacturer(manu),
      economySeats(economy), businessSeats(business), firstClassSeats(firstClass),
      status(AircraftStatus::AVAILABLE), flightHours(0) {
    totalSeats = economy + business + firstClass;
}

void Aircraft::addMaintenanceLog(const MaintenanceLog& log) {
    maintenanceLogs.push_back(log);
    lastMaintenanceDate = log.date;
}

void Aircraft::scheduleNextMaintenance(const std::string& date) {
    nextMaintenanceDate = date;
}

void Aircraft::displayInfo() const {
    std::cout << "\n=== Aircraft Information ===\n";
    std::cout << "Aircraft ID: " << aircraftId << "\n";
    std::cout << "Model: " << model << "\n";
    std::cout << "Manufacturer: " << manufacturer << "\n";
    std::cout << "Total Seats: " << totalSeats << " (Economy: " << economySeats 
              << ", Business: " << businessSeats << ", First: " << firstClassSeats << ")\n";
    std::cout << "Status: ";
    switch(status) {
        case AircraftStatus::AVAILABLE: std::cout << "Available\n"; break;
        case AircraftStatus::IN_FLIGHT: std::cout << "In Flight\n"; break;
        case AircraftStatus::MAINTENANCE: std::cout << "Under Maintenance\n"; break;
        case AircraftStatus::OUT_OF_SERVICE: std::cout << "Out of Service\n"; break;
    }
    std::cout << "Flight Hours: " << flightHours << "\n";
    std::cout << "Maintenance Logs: " << maintenanceLogs.size() << "\n";
}

std::string Aircraft::toJson() const {
    return "{\"aircraftId\":\"" + aircraftId + "\",\"model\":\"" + model + 
           "\",\"totalSeats\":" + std::to_string(totalSeats) + "}";
}



