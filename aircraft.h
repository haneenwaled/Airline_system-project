#ifndef AIRCRAFT_H
#define AIRCRAFT_H

#include <string>
#include <vector>

enum class AircraftStatus {
    AVAILABLE,
    IN_FLIGHT,
    MAINTENANCE,
    OUT_OF_SERVICE
};

struct MaintenanceLog {
    std::string date;
    std::string description;
    std::string technicianName;
    std::vector<std::string> partsReplaced;
};

class Aircraft {
private:
    std::string aircraftId;
    std::string model;
    std::string manufacturer;
    int totalSeats;
    int economySeats;
    int businessSeats;
    int firstClassSeats;
    AircraftStatus status;
    std::string lastMaintenanceDate;
    std::string nextMaintenanceDate;
    std::vector<MaintenanceLog> maintenanceLogs;
    int flightHours;

public:
void initializeSeats(int economySeats, int businessSeats, int firstClassSeats);

    Aircraft(const std::string& id, const std::string& mod, const std::string& manu,
             int economy, int business, int firstClass);
    
    std::string getAircraftId() const { return aircraftId; }
    std::string getModel() const { return model; }
    int getTotalSeats() const { return totalSeats; }
    int getEconomySeats() const { return economySeats; }
    int getBusinessSeats() const { return businessSeats; }
    int getFirstClassSeats() const { return firstClassSeats; }
    AircraftStatus getStatus() const { return status; }
    int getFlightHours() const { return flightHours; }
    
    void setStatus(AircraftStatus s) { status = s; }
    void addFlightHours(int hours) { flightHours += hours; }
    void addMaintenanceLog(const MaintenanceLog& log);
    void scheduleNextMaintenance(const std::string& date);
    
    bool isAvailable() const { return status == AircraftStatus::AVAILABLE; }
    void displayInfo() const;
    std::string toJson() const;
};

#endif
