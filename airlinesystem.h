#ifndef AIRLINE_SYSTEM_H
#define AIRLINE_SYSTEM_H
#include "user.h"
#include "flight.h"
#include "aircraft.h"
#include "reservation.h"
#include <memory>
#include <map>
#include <vector>
#include <fstream>

class AirlineSystem {
private:
 std::map<std::string, std::shared_ptr<User>> users;
    std::map<std::string, std::shared_ptr<Flight>> flights;
    std::map<std::string, std::shared_ptr<Aircraft>> aircraft;
    std::map<std::string, std::shared_ptr<Reservation>> reservations;
    std::shared_ptr<User> currentUser;
    
    void loadData();
    void saveData();
    std::string hashPassword(const std::string& password);
public:
    AirlineSystem();
    ~AirlineSystem();
    std::string generateId(const std::string& prefix);

    bool login(const std::string& username, const std::string& password);
    void logout();
    bool registerPassenger(const std::string& username, const std::string& password,
                          const std::string& fullName, const std::string& email,
                          const std::string& passport, const std::string& phone);
    
    // Admin functions
    void addUser(std::shared_ptr<User> user);
    void addFlight(std::shared_ptr<Flight> flight);
    void addAircraft(std::shared_ptr<Aircraft> plane);
    void updateFlightStatus(const std::string& flightNum, FlightStatus status);
    void assignCrew(const std::string& flightNum, const CrewMember& member);
    void scheduleMainance(const std::string& aircraftId, const MaintenanceLog& log);
    
    // Flight search and booking
    std::vector<std::shared_ptr<Flight>> searchFlights(const std::string& origin,
                                                       const std::string& destination,
                                                       const std::string& date);
    std::shared_ptr<Reservation> createReservation(const std::string& flightNum,
                                                    const std::vector<std::string>& seats);
    bool cancelReservation(const std::string& reservationId);
    bool checkIn(const std::string& reservationId);
    
    // Reporting
    void generateFlightReport();
    void generateReservationReport();
    void generateFinancialReport();
    
    // Display functions
    void displayAllFlights();
    void displayAllAircraft();
    void displayMyReservations();
    void displayFlightDetails(const std::string& flightNum);
    
    // Getters
    std::shared_ptr<User> getCurrentUser() const { return currentUser; }
    std::shared_ptr<Flight> getFlight(const std::string& flightNum);
    std::shared_ptr<Aircraft> getAircraft(const std::string& aircraftId);
};

#endif
