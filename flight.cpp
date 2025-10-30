#include <iostream>
#include <algorithm>
#include"flight.h"
Flight::Flight(const std::string& number, const std::string& orig, const std::string& dest,
               const std::string& depTime, const std::string& arrTime, const std::string& depDate,
               const std::string& aircraft, double price)
    : flightNumber(number), origin(orig), destination(dest), departureTime(depTime),
      arrivalTime(arrTime), departureDate(depDate), aircraftId(aircraft), 
      status(FlightStatus::SCHEDULED), basePrice(price) {}

void Flight::initializeSeats(int economy, int business, int firstClass) {
    seats.clear();
    
    for (int i = 1; i <= firstClass; i++) {
        seats.push_back({"F" + std::to_string(i), SeatClass::FIRST_CLASS, false, ""});
    }
    
    for (int i = 1; i <= business; i++) {
        seats.push_back({"B" + std::to_string(i), SeatClass::BUSINESS, false, ""});
    }
    
    for (int i = 1; i <= economy; i++) {
        seats.push_back({"E" + std::to_string(i), SeatClass::ECONOMY, false, ""});
    }
}

std::vector<Seat> Flight::getAvailableSeats() const {
    std::vector<Seat> available;
    std::copy_if(seats.begin(), seats.end(), std::back_inserter(available),
                 [](const Seat& s) { return !s.isOccupied; });
    return available;
}

bool Flight::bookSeat(const std::string& seatNum, const std::string& passenger) {
    auto it = std::find_if(seats.begin(), seats.end(),
                          [&seatNum](const Seat& s) { return s.seatNumber == seatNum; });
    
    if (it != seats.end() && !it->isOccupied) {
        it->isOccupied = true;
        it->passengerUsername = passenger;
        return true;
    }
    return false;
}

bool Flight::releaseSeat(const std::string& seatNum) {
    auto it = std::find_if(seats.begin(), seats.end(),
                          [&seatNum](const Seat& s) { return s.seatNumber == seatNum; });
    
    if (it != seats.end() && it->isOccupied) {
        it->isOccupied = false;
        it->passengerUsername = "";
        return true;
    }
    return false;
}

void Flight::addCrewMember(const CrewMember& member) {
    crew.push_back(member);
}

int Flight::getAvailableSeatsCount() const {
    return std::count_if(seats.begin(), seats.end(),
                        [](const Seat& s) { return !s.isOccupied; });
}

void Flight::displayInfo() const {
    std::cout << "\n=== Flight Information ===\n";
    std::cout << "Flight Number: " << flightNumber << "\n";
    std::cout << "Route: " << origin << " -> " << destination << "\n";
    std::cout << "Date: " << departureDate << "\n";
    std::cout << "Departure: " << departureTime << " | Arrival: " << arrivalTime << "\n";
    std::cout << "Aircraft: " << aircraftId << "\n";
    std::cout << "Base Price: $" << basePrice << "\n";
    std::cout << "Status: ";
    switch(status) {
        case FlightStatus::SCHEDULED: std::cout << "Scheduled\n"; break;
        case FlightStatus::BOARDING: std::cout << "Boarding\n"; break;
        case FlightStatus::DEPARTED: std::cout << "Departed\n"; break;
        case FlightStatus::IN_FLIGHT: std::cout << "In Flight\n"; break;
        case FlightStatus::LANDED: std::cout << "Landed\n"; break;
        case FlightStatus::DELAYED: std::cout << "Delayed\n"; break;
        case FlightStatus::CANCELLED: std::cout << "Cancelled\n"; break;
    }
    std::cout << "Available Seats: " << getAvailableSeatsCount() << "/" << seats.size() << "\n";
    std::cout << "Crew Members: " << crew.size() << "\n";
}

void Flight::displaySeatMap() const {
    std::cout << "\n=== Seat Map for Flight " << flightNumber << " ===\n";
    std::cout << "Legend: [X] = Occupied, [ ] = Available\n\n";
    
    std::cout << "First Class:\n";
    for (const auto& seat : seats) {
        if (seat.seatClass == SeatClass::FIRST_CLASS) {
            std::cout << seat.seatNumber << (seat.isOccupied ? "[X] " : "[ ] ");
        }
    }
    
    std::cout << "\n\nBusiness Class:\n";
    for (const auto& seat : seats) {
        if (seat.seatClass == SeatClass::BUSINESS) {
            std::cout << seat.seatNumber << (seat.isOccupied ? "[X] " : "[ ] ");
        }
    }
    
    std::cout << "\n\nEconomy Class:\n";
    int count = 0;
    for (const auto& seat : seats) {
        if (seat.seatClass == SeatClass::ECONOMY) {
            std::cout << seat.seatNumber << (seat.isOccupied ? "[X] " : "[ ] ");
            if (++count % 6 == 0) std::cout << "\n";
        }
    }
    std::cout << "\n";
}

std::string Flight::toJson() const {
    return "{\"flightNumber\":\"" + flightNumber + "\",\"origin\":\"" + origin + 
           "\",\"destination\":\"" + destination + "\",\"departureDate\":\"" + 
           departureDate + "\",\"price\":" + std::to_string(basePrice) + "}";
}
