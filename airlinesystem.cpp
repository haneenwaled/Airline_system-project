#include "airlinesystem.h"
#include <iostream>
#include <algorithm>
#include <iomanip>

AirlineSystem::AirlineSystem() {
    loadData();
}

AirlineSystem::~AirlineSystem() {
    saveData();
}

void AirlineSystem::loadData() {
    // Initialize with sample data
    auto admin = std::make_shared<Administrator>("admin", "admin123", "System Admin", "admin@airline.com");
    users[admin->getUsername()] = admin;
    
    auto agent = std::make_shared<BookingAgent>("agent1", "agent123", "John Agent", 
                                                "agent@airline.com", "AG001");
    users[agent->getUsername()] = agent;
    
    // Sample aircraft
    auto plane1 = std::make_shared<Aircraft>("AC001", "Boeing 737", "Boeing", 150, 20, 10);
    plane1->initializeSeats(150, 20, 10);
    aircraft[plane1->getAircraftId()] = plane1;
    
    auto plane2 = std::make_shared<Aircraft>("AC002", "Airbus A320", "Airbus", 140, 24, 12);
    aircraft[plane2->getAircraftId()] = plane2;
    
    // Sample flights
    auto flight1 = std::make_shared<Flight>("FL001", "Cairo", "Dubai", "08:00", "12:00",
                                           "2025-10-20", "AC001", 299.99);
    flight1->initializeSeats(150, 20, 10);
    flights[flight1->getFlightNumber()] = flight1;
    
    auto flight2 = std::make_shared<Flight>("FL002", "Cairo", "London", "14:00", "18:30",
                                           "2025-10-20", "AC002", 499.99);
    flight2->initializeSeats(140, 24, 12);
    flights[flight2->getFlightNumber()] = flight2;
    
    auto flight3 = std::make_shared<Flight>("FL003", "Dubai", "New York", "22:00", "06:00",
                                           "2025-10-21", "AC001", 799.99);
    flight3->initializeSeats(150, 20, 10);
    flights[flight3->getFlightNumber()] = flight3;
    
    std::cout << "System initialized with sample data.\n";
}

void AirlineSystem::saveData() {
    std::ofstream file("airline_data.txt");
    if (file.is_open()) {
        file << "=== Airline System Data ===\n";
        file << "Users: " << users.size() << "\n";
        file << "Flights: " << flights.size() << "\n";
        file << "Aircraft: " << aircraft.size() << "\n";
        file << "Reservations: " << reservations.size() << "\n";
        file.close();
        std::cout << "Data saved successfully.\n";
    }
}

std::string AirlineSystem::hashPassword(const std::string& password) {
    // Simple hash simulation (in production, use proper hashing like bcrypt)
    return password;
}

bool AirlineSystem::login(const std::string& username, const std::string& password) {
    auto it = users.find(username);
    if (it != users.end() && it->second->verifyPassword(password) && it->second->getIsActive()) {
        currentUser = it->second;
        return true;
    }
    return false;
}

void AirlineSystem::logout() {
    currentUser = nullptr;
}

bool AirlineSystem::registerPassenger(const std::string& username, const std::string& password,
                                     const std::string& fullName, const std::string& email,
                                     const std::string& passport, const std::string& phone) {
    if (users.find(username) != users.end()) {
        return false; // Username already exists
    }
    
    auto passenger = std::make_shared<Passenger>(username, hashPassword(password), 
                                                 fullName, email, passport, phone);
    users[username] = passenger;
    return true;
}

void AirlineSystem::addUser(std::shared_ptr<User> user) {
    if (currentUser && currentUser->getRole() == UserRole::ADMINISTRATOR) {
        users[user->getUsername()] = user;
        std::cout << "User added successfully.\n";
    } else {
        std::cout << "Access denied. Admin privileges required.\n";
    }
}

void AirlineSystem::addFlight(std::shared_ptr<Flight> flight) {
    if (currentUser && currentUser->getRole() == UserRole::ADMINISTRATOR) {
        flights[flight->getFlightNumber()] = flight;
        std::cout << "Flight added successfully.\n";
    } else {
        std::cout << "Access denied. Admin privileges required.\n";
    }
}

void AirlineSystem::addAircraft(std::shared_ptr<Aircraft> plane) {
    if (currentUser && currentUser->getRole() == UserRole::ADMINISTRATOR) {
        aircraft[plane->getAircraftId()] = plane;
        std::cout << "Aircraft added successfully.\n";
    } else {
        std::cout << "Access denied. Admin privileges required.\n";
    }
}

void AirlineSystem::updateFlightStatus(const std::string& flightNum, FlightStatus status) {
    if (currentUser && (currentUser->getRole() == UserRole::ADMINISTRATOR || 
                       currentUser->getRole() == UserRole::BOOKING_AGENT)) {
        auto it = flights.find(flightNum);
        if (it != flights.end()) {
            it->second->setStatus(status);
            std::cout << "Flight status updated successfully.\n";
        } else {
            std::cout << "Flight not found.\n";
        }
    } else {
        std::cout << "Access denied.\n";
    }
}

void AirlineSystem::assignCrew(const std::string& flightNum, const CrewMember& member) {
    if (currentUser && currentUser->getRole() == UserRole::ADMINISTRATOR) {
        auto it = flights.find(flightNum);
        if (it != flights.end()) {
            it->second->addCrewMember(member);
            std::cout << "Crew member assigned successfully.\n";
        } else {
            std::cout << "Flight not found.\n";
        }
    } else {
        std::cout << "Access denied. Admin privileges required.\n";
    }
}

void AirlineSystem::scheduleMainance(const std::string& aircraftId, const MaintenanceLog& log) {
    if (currentUser && currentUser->getRole() == UserRole::ADMINISTRATOR) {
        auto it = aircraft.find(aircraftId);
        if (it != aircraft.end()) {
            it->second->addMaintenanceLog(log);
            it->second->setStatus(AircraftStatus::MAINTENANCE);
            std::cout << "Maintenance scheduled successfully.\n";
        } else {
            std::cout << "Aircraft not found.\n";
        }
    } else {
        std::cout << "Access denied. Admin privileges required.\n";
    }
}

std::vector<std::shared_ptr<Flight>> AirlineSystem::searchFlights(const std::string& origin,
                                                                   const std::string& destination,
                                                                   const std::string& date) {
    std::vector<std::shared_ptr<Flight>> results;
    
    for (const auto& pair : flights) {
        auto flight = pair.second;
        bool matchOrigin = origin.empty() || flight->getOrigin() == origin;
        bool matchDest = destination.empty() || flight->getDestination() == destination;
        bool matchDate = date.empty() || flight->getDepartureDate() == date;
        
        if (matchOrigin && matchDest && matchDate && 
            flight->getStatus() == FlightStatus::SCHEDULED) {
            results.push_back(flight);
        }
    }
    
    return results;
}

std::shared_ptr<Reservation> AirlineSystem::createReservation(const std::string& flightNum,
                                                               const std::vector<std::string>& seats) {
    if (!currentUser) {
        std::cout << "Please login first.\n";
        return nullptr;
    }
    
    auto flightIt = flights.find(flightNum);
    if (flightIt == flights.end()) {
        std::cout << "Flight not found.\n";
        return nullptr;
    }
    
    auto flight = flightIt->second;
    
    // Check seat availability and book
    for (const auto& seatNum : seats) {
        if (!flight->bookSeat(seatNum, currentUser->getUsername())) {
            std::cout << "Seat " << seatNum << " is not available.\n";
            // Release previously booked seats
            for (const auto& booked : seats) {
                if (booked == seatNum) break;
                flight->releaseSeat(booked);
            }
            return nullptr;
        }
    }
    
    // Calculate total price
    double totalPrice = flight->getBasePrice() * seats.size();
    
    // Create reservation
    std::string resId = generateId("RES");
    auto reservation = std::make_shared<Reservation>(resId, currentUser->getUsername(),
                                                     flightNum, seats, totalPrice);
    
    reservations[resId] = reservation;
    
    // Add loyalty points for passengers
    if (currentUser->getRole() == UserRole::PASSENGER) {
        auto passenger = std::dynamic_pointer_cast<Passenger>(currentUser);
        passenger->addLoyaltyPoints(static_cast<int>(totalPrice / 10));
        passenger->addToHistory(flightNum);
    }
    
    // Increment booking count for agents
    if (currentUser->getRole() == UserRole::BOOKING_AGENT) {
        auto agent = std::dynamic_pointer_cast<BookingAgent>(currentUser);
        agent->incrementBookings();
    }
    
    std::cout << "Reservation created successfully!\n";
    return reservation;
}

bool AirlineSystem::cancelReservation(const std::string& reservationId) {
    auto it = reservations.find(reservationId);
    if (it == reservations.end()) {
        std::cout << "Reservation not found.\n";
        return false;
    }
    
    auto reservation = it->second;
    
    // Check if user owns this reservation or is admin
    if (currentUser->getUsername() != reservation->getPassengerUsername() &&
        currentUser->getRole() != UserRole::ADMINISTRATOR) {
        std::cout << "Access denied.\n";
        return false;
    }
    
    // Release seats
    auto flightIt = flights.find(reservation->getFlightNumber());
    if (flightIt != flights.end()) {
        for (const auto& seat : reservation->getSeatNumbers()) {
            flightIt->second->releaseSeat(seat);
        }
    }
    
    // Process refund
    reservation->processRefund();
    std::cout << "Reservation cancelled and refund processed.\n";
    return true;
}

bool AirlineSystem::checkIn(const std::string& reservationId) {
    auto it = reservations.find(reservationId);
    if (it == reservations.end()) {
        std::cout << "Reservation not found.\n";
        return false;
    }
    
    auto reservation = it->second;
    
    if (currentUser->getUsername() != reservation->getPassengerUsername() &&
        currentUser->getRole() != UserRole::BOOKING_AGENT) {
        std::cout << "Access denied.\n";
        return false;
    }
    
    std::string boardingPass = generateId("BP");
    reservation->checkIn(boardingPass);
    
    std::cout << "\n========================================\n";
    std::cout << "       BOARDING PASS\n";
    std::cout << "========================================\n";
    std::cout << "Boarding Pass: " << boardingPass << "\n";
    std::cout << "Flight: " << reservation->getFlightNumber() << "\n";
    std::cout << "Passenger: " << reservation->getPassengerUsername() << "\n";
    std::cout << "Seats: ";
    for (const auto& seat : reservation->getSeatNumbers()) {
        std::cout << seat << " ";
    }
    std::cout << "\n========================================\n";
    
    return true;
}

void AirlineSystem::generateFlightReport() {
    if (currentUser && currentUser->getRole() == UserRole::ADMINISTRATOR) {
        std::cout << "\n=== FLIGHT PERFORMANCE REPORT ===\n";
        std::cout << "Total Flights: " << flights.size() << "\n\n";
        
        int scheduled = 0, departed = 0, delayed = 0, cancelled = 0;
        
        for (const auto& pair : flights) {
            auto flight = pair.second;
            switch(flight->getStatus()) {
                case FlightStatus::SCHEDULED: scheduled++; break;
                case FlightStatus::DEPARTED: 
                case FlightStatus::IN_FLIGHT: 
                case FlightStatus::LANDED: departed++; break;
                case FlightStatus::DELAYED: delayed++; break;
                case FlightStatus::CANCELLED: cancelled++; break;
                default: break;
            }
        }
        
        std::cout << "Scheduled: " << scheduled << "\n";
        std::cout << "Departed: " << departed << "\n";
        std::cout << "Delayed: " << delayed << "\n";
        std::cout << "Cancelled: " << cancelled << "\n";
    } else {
        std::cout << "Access denied. Admin privileges required.\n";
    }
}

void AirlineSystem::generateReservationReport() {
    if (currentUser && currentUser->getRole() == UserRole::ADMINISTRATOR) {
        std::cout << "\n=== RESERVATION STATISTICS ===\n";
        std::cout << "Total Reservations: " << reservations.size() << "\n\n";
        
        int confirmed = 0, checkedIn = 0, cancelled = 0;
        
        for (const auto& pair : reservations) {
            auto res = pair.second;
            switch(res->getStatus()) {
                case ReservationStatus::CONFIRMED: confirmed++; break;
                case ReservationStatus::CHECKED_IN: checkedIn++; break;
                case ReservationStatus::CANCELLED: cancelled++; break;
                default: break;
            }
        }
        
        std::cout << "Confirmed: " << confirmed << "\n";
        std::cout << "Checked In: " << checkedIn << "\n";
        std::cout << "Cancelled: " << cancelled << "\n";
    } else {
        std::cout << "Access denied. Admin privileges required.\n";
    }
}

void AirlineSystem::generateFinancialReport() {
    if (currentUser && currentUser->getRole() == UserRole::ADMINISTRATOR) {
        std::cout << "\n=== FINANCIAL SUMMARY ===\n";
        
        double totalRevenue = 0.0;
        double refundedAmount = 0.0;
        
        for (const auto& pair : reservations) {
            auto res = pair.second;
            if (res->getPayment().status == PaymentStatus::COMPLETED) {
                totalRevenue += res->getPayment().amount;
            } else if (res->getPayment().status == PaymentStatus::REFUNDED) {
                refundedAmount += res->getPayment().amount;
            }
        }
        
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Total Revenue: $" << totalRevenue << "\n";
        std::cout << "Refunded Amount: $" << refundedAmount << "\n";
        std::cout << "Net Revenue: $" << (totalRevenue - refundedAmount) << "\n";
    } else {
        std::cout << "Access denied. Admin privileges required.\n";
    }
}

void AirlineSystem::displayAllFlights() {
    std::cout << "\n=== ALL FLIGHTS ===\n";
    if (flights.empty()) {
        std::cout << "No flights available.\n";
        return;
    }
    
    for (const auto& pair : flights) {
        pair.second->displayInfo();
        std::cout << "-----------------------------------\n";
    }
}

void AirlineSystem::displayAllAircraft() {
    if (currentUser && currentUser->getRole() == UserRole::ADMINISTRATOR) {
        std::cout << "\n=== AIRCRAFT FLEET ===\n";
        if (aircraft.empty()) {
            std::cout << "No aircraft in fleet.\n";
            return;
        }
        
        for (const auto& pair : aircraft) {
            pair.second->displayInfo();
            std::cout << "-----------------------------------\n";
        }
    } else {
        std::cout << "Access denied. Admin privileges required.\n";
    }
}

void AirlineSystem::displayMyReservations() {
    if (!currentUser) {
        std::cout << "Please login first.\n";
        return;
    }
    
    std::cout << "\n=== MY RESERVATIONS ===\n";
    bool found = false;
    
    for (const auto& pair : reservations) {
        auto res = pair.second;
        if (res->getPassengerUsername() == currentUser->getUsername()) {
            res->displayInfo();
            std::cout << "-----------------------------------\n";
            found = true;
        }
    }
    
    if (!found) {
        std::cout << "No reservations found.\n";
    }
}

void AirlineSystem::displayFlightDetails(const std::string& flightNum) {
    auto it = flights.find(flightNum);
    if (it != flights.end()) {
        it->second->displayInfo();
        it->second->displaySeatMap();
    } else {
        std::cout << "Flight not found.\n";
    }
}

std::shared_ptr<Flight> AirlineSystem::getFlight(const std::string& flightNum) {
    auto it = flights.find(flightNum);
    return (it != flights.end()) ? it->second : nullptr;
}

std::shared_ptr<Aircraft> AirlineSystem::getAircraft(const std::string& aircraftId) {
    auto it = aircraft.find(aircraftId);
    return (it != aircraft.end()) ? it->second : nullptr;
}