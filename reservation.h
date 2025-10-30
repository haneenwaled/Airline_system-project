#ifndef RESERVATION_H
#define RESERVATION_H

#include <string>
#include <vector>

enum class ReservationStatus {
    PENDING,
    CONFIRMED,
    CHECKED_IN,
    CANCELLED
};

enum class PaymentStatus {
    PENDING,
    COMPLETED,
    REFUNDED,
    FAILED
};

struct Payment {
    std::string paymentId;
    double amount;
    std::string method;
    PaymentStatus status;
    std::string transactionDate;
};

class Reservation {
private:
    std::string reservationId;
    std::string passengerUsername;
    std::string flightNumber;
    std::vector<std::string> seatNumbers;
    ReservationStatus status;
    std::string bookingDate;
    Payment payment;
    bool checkedIn;
    std::string boardingPass;

public:
    Reservation(const std::string& id, const std::string& passenger, 
                const std::string& flight, const std::vector<std::string>& seats,
                double amount);
    
    std::string getReservationId() const { return reservationId; }
    std::string getPassengerUsername() const { return passengerUsername; }
    std::string getFlightNumber() const { return flightNumber; }
    std::vector<std::string> getSeatNumbers() const { return seatNumbers; }
    ReservationStatus getStatus() const { return status; }
    bool isCheckedIn() const { return checkedIn; }
    Payment getPayment() const { return payment; }
    
    void setStatus(ReservationStatus s) { status = s; }
    void confirmPayment();
    void processRefund();
    void checkIn(const std::string& pass);
    
    void displayInfo() const;
    std::string toJson() const;
};

#endif