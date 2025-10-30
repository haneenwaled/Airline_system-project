#include <iostream>
#include <ctime>
#include <random>
#include "reservation.h"
std::string generateId(const std::string& prefix) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(10000, 99999);
    return prefix + std::to_string(dis(gen));
}

Reservation::Reservation(const std::string& id, const std::string& passenger, 
                         const std::string& flight, const std::vector<std::string>& seats,
                         double amount)
    : reservationId(id), passengerUsername(passenger), flightNumber(flight),
      seatNumbers(seats), status(ReservationStatus::PENDING), 
      bookingDate("2025-10-12"), checkedIn(false) {
    
    payment.paymentId = generateId("PAY");
    payment.amount = amount;
    payment.method = "Credit Card";
    payment.status = PaymentStatus::PENDING;
    payment.transactionDate = bookingDate;
}

void Reservation::confirmPayment() {
    payment.status = PaymentStatus::COMPLETED;
    status = ReservationStatus::CONFIRMED;
}

void Reservation::processRefund() {
    if (status == ReservationStatus::CONFIRMED || status == ReservationStatus::PENDING) {
        payment.status = PaymentStatus::REFUNDED;
        status = ReservationStatus::CANCELLED;
    }
}

void Reservation::checkIn(const std::string& pass) {
    if (status == ReservationStatus::CONFIRMED) {
        checkedIn = true;
        status = ReservationStatus::CHECKED_IN;
        boardingPass = pass;
    }
}

void Reservation::displayInfo() const {
    std::cout << "\n=== Reservation Details ===\n";
    std::cout << "Reservation ID: " << reservationId << "\n";
    std::cout << "Passenger: " << passengerUsername << "\n";
    std::cout << "Flight: " << flightNumber << "\n";
    std::cout << "Seats: ";
    for (const auto& seat : seatNumbers) {
        std::cout << seat << " ";
    }
    std::cout << "\nBooking Date: " << bookingDate << "\n";
    std::cout << "Status: ";
    switch(status) {
        case ReservationStatus::PENDING: std::cout << "Pending\n"; break;
        case ReservationStatus::CONFIRMED: std::cout << "Confirmed\n"; break;
        case ReservationStatus::CHECKED_IN: std::cout << "Checked In\n"; break;
        case ReservationStatus::CANCELLED: std::cout << "Cancelled\n"; break;
    }
    std::cout << "Payment Amount: $" << payment.amount << "\n";
    std::cout << "Payment Status: ";
    switch(payment.status) {
        case PaymentStatus::PENDING: std::cout << "Pending\n"; break;
        case PaymentStatus::COMPLETED: std::cout << "Completed\n"; break;
        case PaymentStatus::REFUNDED: std::cout << "Refunded\n"; break;
        case PaymentStatus::FAILED: std::cout << "Failed\n"; break;
    }
    std::cout << "Checked In: " << (checkedIn ? "Yes" : "No") << "\n";
}

std::string Reservation::toJson() const {
    return "{\"reservationId\":\"" + reservationId + "\",\"passenger\":\"" + 
           passengerUsername + "\",\"flight\":\"" + flightNumber + 
           "\",\"amount\":" + std::to_string(payment.amount) + "}";
}