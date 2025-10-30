// ==================== User.h ====================
#ifndef USER_H
#define USER_H

#include <string>
#include <vector>

enum class UserRole {
    ADMINISTRATOR,
    BOOKING_AGENT,
    PASSENGER
};

class User {
protected:
    std::string username;
    std::string password;
    std::string fullName;
    std::string email;
    UserRole role;
    bool isActive;

public:
    User(const std::string& user, const std::string& pass, const std::string& name, 
         const std::string& mail, UserRole r);
    virtual ~User() = default;

    std::string getUsername() const { return username; }
    std::string getFullName() const { return fullName; }
    std::string getEmail() const { return email; }
    UserRole getRole() const { return role; }
    bool getIsActive() const { return isActive; }
    
    void setPassword(const std::string& newPass) { password = newPass; }
    void setEmail(const std::string& newEmail) { email = newEmail; }
    void setActive(bool active) { isActive = active; }
    
    bool verifyPassword(const std::string& pass) const;
    virtual void displayInfo() const;
    virtual std::string toJson() const;
};

class Administrator : public User {
public:
    Administrator(const std::string& user, const std::string& pass, 
                  const std::string& name, const std::string& mail);
    void displayInfo() const override;
};

class BookingAgent : public User {
private:
    std::string agentId;
    int bookingsProcessed;

public:
    BookingAgent(const std::string& user, const std::string& pass, 
                 const std::string& name, const std::string& mail, const std::string& agentId);
    
    std::string getAgentId() const { return agentId; }
    int getBookingsProcessed() const { return bookingsProcessed; }
    void incrementBookings() { bookingsProcessed++; }
    
    void displayInfo() const override;
    std::string toJson() const override;
};

class Passenger : public User {
private:
    std::string passportNumber;
    std::string phoneNumber;
    int loyaltyPoints;
    std::vector<std::string> travelHistory;

public:
    Passenger(const std::string& user, const std::string& pass, 
              const std::string& name, const std::string& mail, 
              const std::string& passport, const std::string& phone);
    
    std::string getPassportNumber() const { return passportNumber; }
    std::string getPhoneNumber() const { return phoneNumber; }
    int getLoyaltyPoints() const { return loyaltyPoints; }
    
    void addLoyaltyPoints(int points) { loyaltyPoints += points; }
    void redeemPoints(int points);
    void addToHistory(const std::string& flightNumber);
    std::vector<std::string> getTravelHistory() const { return travelHistory; }
    
    void displayInfo() const override;
    std::string toJson() const override;
};

#endif