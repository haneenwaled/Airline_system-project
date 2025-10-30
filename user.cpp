#include <iostream>
#include <algorithm>
#include"user.h"
User::User(const std::string& user, const std::string& pass, const std::string& name, 
           const std::string& mail, UserRole r)
    : username(user), password(pass), fullName(name), email(mail), role(r), isActive(true) {}

bool User::verifyPassword(const std::string& pass) const {
    return password == pass;
}

void User::displayInfo() const {
    std::cout << "Username: " << username << "\n";
    std::cout << "Full Name: " << fullName << "\n";
    std::cout << "Email: " << email << "\n";
    std::cout << "Status: " << (isActive ? "Active" : "Inactive") << "\n";
}

std::string User::toJson() const {
    return "{\"username\":\"" + username + "\",\"fullName\":\"" + fullName + 
           "\",\"email\":\"" + email + "\",\"isActive\":" + 
           (isActive ? "true" : "false") + "}";
}

Administrator::Administrator(const std::string& user, const std::string& pass, 
                             const std::string& name, const std::string& mail)
    : User(user, pass, name, mail, UserRole::ADMINISTRATOR) {}

void Administrator::displayInfo() const {
    std::cout << "\n=== Administrator Profile ===\n";
    User::displayInfo();
    std::cout << "Role: Administrator\n";
}

BookingAgent::BookingAgent(const std::string& user, const std::string& pass, 
                           const std::string& name, const std::string& mail, 
                           const std::string& agentId)
    : User(user, pass, name, mail, UserRole::BOOKING_AGENT), 
      agentId(agentId), bookingsProcessed(0) {}

void BookingAgent::displayInfo() const {
    std::cout << "\n=== Booking Agent Profile ===\n";
    User::displayInfo();
    std::cout << "Agent ID: " << agentId << "\n";
    std::cout << "Bookings Processed: " << bookingsProcessed << "\n";
}

std::string BookingAgent::toJson() const {
    return "{\"username\":\"" + username + "\",\"fullName\":\"" + fullName + 
           "\",\"email\":\"" + email + "\",\"agentId\":\"" + agentId + 
           "\",\"bookingsProcessed\":" + std::to_string(bookingsProcessed) + 
           ",\"isActive\":" + (isActive ? "true" : "false") + "}";
}

Passenger::Passenger(const std::string& user, const std::string& pass, 
                     const std::string& name, const std::string& mail, 
                     const std::string& passport, const std::string& phone)
    : User(user, pass, name, mail, UserRole::PASSENGER), 
      passportNumber(passport), phoneNumber(phone), loyaltyPoints(0) {}

void Passenger::redeemPoints(int points) {
    if (points <= loyaltyPoints) {
        loyaltyPoints -= points;
    } else {
        throw std::runtime_error("Insufficient loyalty points");
    }
}

void Passenger::addToHistory(const std::string& flightNumber) {
    travelHistory.push_back(flightNumber);
}

void Passenger::displayInfo() const {
    std::cout << "\n=== Passenger Profile ===\n";
    User::displayInfo();
    std::cout << "Passport: " << passportNumber << "\n";
    std::cout << "Phone: " << phoneNumber << "\n";
    std::cout << "Loyalty Points: " << loyaltyPoints << "\n";
    std::cout << "Flights Taken: " << travelHistory.size() << "\n";
}

std::string Passenger::toJson() const {
    return "{\"username\":\"" + username + "\",\"fullName\":\"" + fullName + 
           "\",\"email\":\"" + email + "\",\"passport\":\"" + passportNumber + 
           "\",\"phone\":\"" + phoneNumber + "\",\"loyaltyPoints\":" + 
           std::to_string(loyaltyPoints) + ",\"isActive\":" + 
           (isActive ? "true" : "false") + "}";
}
