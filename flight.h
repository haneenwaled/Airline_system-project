#ifndef FLIGHT_H
#define FLIGHT_H

#include <string>
#include <vector>
#include <memory>
#include <map>

enum class FlightStatus {
    SCHEDULED,
    BOARDING,
    DEPARTED,
    IN_FLIGHT,
    LANDED,
    DELAYED,
    CANCELLED
};

enum class SeatClass {
    ECONOMY,
    BUSINESS,
    FIRST_CLASS
};

struct Seat {
    std::string seatNumber;
    SeatClass seatClass;
    bool isOccupied;
    std::string passengerUsername;
};

struct CrewMember {
    std::string name;
    std::string role;
    int flightHoursCurrent;
};

class Flight {
private:
    std::string flightNumber;
    std::string origin;
    std::string destination;
    std::string departureTime;
    std::string arrivalTime;
    std::string aircraftId;
    FlightStatus status;
    double basePrice;
    std::vector<Seat> seats;
    std::vector<CrewMember> crew;
    std::string departureDate;

public:
    Flight(const std::string& number, const std::string& orig, const std::string& dest,
           const std::string& depTime, const std::string& arrTime, const std::string& depDate,
           const std::string& aircraft, double price);
    
    std::string getFlightNumber() const { return flightNumber; }
    std::string getOrigin() const { return origin; }
    std::string getDestination() const { return destination; }
    std::string getDepartureTime() const { return departureTime; }
    std::string getArrivalTime() const { return arrivalTime; }
    std::string getDepartureDate() const { return departureDate; }
    std::string getAircraftId() const { return aircraftId; }
    FlightStatus getStatus() const { return status; }
    double getBasePrice() const { return basePrice; }
    
    void setStatus(FlightStatus s) { status = s; }
    void setDepartureTime(const std::string& time) { departureTime = time; }
    void setArrivalTime(const std::string& time) { arrivalTime = time; }
    
    void initializeSeats(int economy, int business, int firstClass);
    std::vector<Seat> getAvailableSeats() const;
    bool bookSeat(const std::string& seatNum, const std::string& passenger);
    bool releaseSeat(const std::string& seatNum);
    void addCrewMember(const CrewMember& member);
    
    int getAvailableSeatsCount() const;
    void displayInfo() const;
    void displaySeatMap() const;
    std::string toJson() const;
};

#endif
