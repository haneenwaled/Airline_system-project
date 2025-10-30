// ==================== main.cpp ====================
#include "AirlineSystem.h"
#include <iostream>
#include <limits>
#include "json.hpp"



void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pause() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

void displayMainMenu() {
    std::cout << "\n========================================\n";
    std::cout << "  AIRLINE RESERVATION SYSTEM\n";
    std::cout << "========================================\n";
    std::cout << "1. Login\n";
    std::cout << "2. Register (Passenger)\n";
    std::cout << "3. Exit\n";
    std::cout << "========================================\n";
    std::cout << "Enter choice: ";
}

void displayAdminMenu() {
    std::cout << "\n========================================\n";
    std::cout << "  ADMINISTRATOR MENU\n";
    std::cout << "========================================\n";
    std::cout << "1. View All Flights\n";
    std::cout << "2. View All Aircraft\n";
    std::cout << "3. Add New Flight\n";
    std::cout << "4. Update Flight Status\n";
    std::cout << "5. Assign Crew to Flight\n";
    std::cout << "6. Schedule Aircraft Maintenance\n";
    std::cout << "7. Generate Flight Report\n";
    std::cout << "8. Generate Reservation Report\n";
    std::cout << "9. Generate Financial Report\n";
    std::cout << "10. Add Booking Agent\n";
    std::cout << "0. Logout\n";
    std::cout << "========================================\n";
    std::cout << "Enter choice: ";
}

void displayAgentMenu() {
    std::cout << "\n========================================\n";
    std::cout << "  BOOKING AGENT MENU\n";
    std::cout << "========================================\n";
    std::cout << "1. Search Flights\n";
    std::cout << "2. View All Flights\n";
    std::cout << "3. Create Reservation\n";
    std::cout << "4. Cancel Reservation\n";
    std::cout << "5. Check-In Passenger\n";
    std::cout << "6. View Flight Details\n";
    std::cout << "7. Update Flight Status\n";
    std::cout << "0. Logout\n";
    std::cout << "========================================\n";
    std::cout << "Enter choice: ";
}

void displayPassengerMenu() {
    std::cout << "\n========================================\n";
    std::cout << "  PASSENGER MENU\n";
    std::cout << "========================================\n";
    std::cout << "1. Search Flights\n";
    std::cout << "2. View All Flights\n";
    std::cout << "3. Book Flight\n";
    std::cout << "4. My Reservations\n";
    std::cout << "5. Cancel Reservation\n";
    std::cout << "6. Online Check-In\n";
    std::cout << "7. View My Profile\n";
    std::cout << "8. View Flight Details\n";
    std::cout << "0. Logout\n";
    std::cout << "========================================\n";
    std::cout << "Enter choice: ";
}

void handleAdminMenu(AirlineSystem& system) {
    int choice;
    
    while (true) {
        displayAdminMenu();
        std::cin >> choice;
        
        if (choice == 0) break;
        
        switch (choice) {
            case 1:
                system.displayAllFlights();
                pause();
                break;
                
            case 2:
                system.displayAllAircraft();
                pause();
                break;
                
            case 3: {
                std::string flightNum, origin, dest, depTime, arrTime, date, aircraftId;
                double price;
                
                std::cout << "\n=== Add New Flight ===\n";
                std::cout << "Flight Number: "; std::cin >> flightNum;
                std::cout << "Origin: "; std::cin >> origin;
                std::cout << "Destination: "; std::cin >> dest;
                std::cout << "Departure Time (HH:MM): "; std::cin >> depTime;
                std::cout << "Arrival Time (HH:MM): "; std::cin >> arrTime;
                std::cout << "Departure Date (YYYY-MM-DD): "; std::cin >> date;
                std::cout << "Aircraft ID: "; std::cin >> aircraftId;
                std::cout << "Base Price: $"; std::cin >> price;
                
                auto aircraft = system.getAircraft(aircraftId);
                if (aircraft) {
                    auto flight = std::make_shared<Flight>(flightNum, origin, dest,
                                                          depTime, arrTime, date,
                                                          aircraftId, price);
                    flight->initializeSeats(aircraft->getEconomySeats(),
                                           aircraft->getBusinessSeats(),
                                           aircraft->getFirstClassSeats());
                    system.addFlight(flight);
                } else {
                    std::cout << "Aircraft not found!\n";
                }
                pause();
                break;
            }
            
            case 4: {
                std::string flightNum;
                int status;
                
                std::cout << "Flight Number: "; std::cin >> flightNum;
                std::cout << "Status (0=Scheduled, 1=Boarding, 2=Departed, 3=InFlight, 4=Landed, 5=Delayed, 6=Cancelled): ";
                std::cin >> status;
                
                system.updateFlightStatus(flightNum, static_cast<FlightStatus>(status));
                pause();
                break;
            }
            
            case 5: {
                std::string flightNum, name, role;
                
                std::cout << "Flight Number: "; std::cin >> flightNum;
                std::cout << "Crew Member Name: "; std::cin.ignore(); std::getline(std::cin, name);
                std::cout << "Role (Pilot/Attendant): "; std::getline(std::cin, role);
                
                CrewMember member{name, role, 0};
                system.assignCrew(flightNum, member);
                pause();
                break;
            }
            
            case 6: {
                std::string aircraftId, date, desc, techName;
                
                std::cout << "Aircraft ID: "; std::cin >> aircraftId;
                std::cout << "Maintenance Date: "; std::cin >> date;
                std::cout << "Description: "; std::cin.ignore(); std::getline(std::cin, desc);
                std::cout << "Technician Name: "; std::getline(std::cin, techName);
                
                MaintenanceLog log{date, desc, techName, {}};
                system.scheduleMainance(aircraftId, log);
                pause();
                break;
            }
            
            case 7:
                system.generateFlightReport();
                pause();
                break;
                
            case 8:
                system.generateReservationReport();
                pause();
                break;
                
            case 9:
                system.generateFinancialReport();
                pause();
                break;
                
            case 10: {
                std::string username, password, fullName, email, agentId;
                
                std::cout << "\n=== Add Booking Agent ===\n";
                std::cout << "Username: "; std::cin >> username;
                std::cout << "Password: "; std::cin >> password;
                std::cout << "Full Name: "; std::cin.ignore(); std::getline(std::cin, fullName);
                std::cout << "Email: "; std::cin >> email;
                std::cout << "Agent ID: "; std::cin >> agentId;
                
                auto agent = std::make_shared<BookingAgent>(username, password, fullName, email, agentId);
                system.addUser(agent);
                pause();
                break;
            }
            
            default:
                std::cout << "Invalid choice!\n";
                pause();
        }
    }
}

void handleAgentMenu(AirlineSystem& system) {
    int choice;
    
    while (true) {
        displayAgentMenu();
        std::cin >> choice;
        
        if (choice == 0) break;
        
        switch (choice) {
            case 1: {
                std::string origin, dest, date;
                std::cout << "Origin (or press Enter for any): "; std::cin.ignore(); std::getline(std::cin, origin);
                std::cout << "Destination (or press Enter for any): "; std::getline(std::cin, dest);
                std::cout << "Date YYYY-MM-DD (or press Enter for any): "; std::getline(std::cin, date);
                
                auto results = system.searchFlights(origin, dest, date);
                std::cout << "\nFound " << results.size() << " flights:\n";
                for (const auto& flight : results) {
                    flight->displayInfo();
                    std::cout << "-----------------------------------\n";
                }
                pause();
                break;
            }
            
            case 2:
                system.displayAllFlights();
                pause();
                break;
                
            case 3: {
                std::string flightNum, passenger;
                int numSeats;
                
                std::cout << "Flight Number: "; std::cin >> flightNum;
                std::cout << "Passenger Username: "; std::cin >> passenger;
                std::cout << "Number of Seats: "; std::cin >> numSeats;
                
                auto flight = system.getFlight(flightNum);
                if (flight) {
                    flight->displaySeatMap();
                    
                    std::vector<std::string> seats;
                    for (int i = 0; i < numSeats; i++) {
                        std::string seat;
                        std::cout << "Enter seat " << (i+1) << ": ";
                        std::cin >> seat;
                        seats.push_back(seat);
                    }
                    
                    auto reservation = system.createReservation(flightNum, seats);
                    if (reservation) {
                        reservation->confirmPayment();
                        reservation->displayInfo();
                    }
                }
                pause();
                break;
            }
            
            case 4: {
                std::string resId;
                std::cout << "Reservation ID: "; std::cin >> resId;
                system.cancelReservation(resId);
                pause();
                break;
            }
            
            case 5: {
                std::string resId;
                std::cout << "Reservation ID: "; std::cin >> resId;
                system.checkIn(resId);
                pause();
                break;
            }
            
            case 6: {
                std::string flightNum;
                std::cout << "Flight Number: "; std::cin >> flightNum;
                system.displayFlightDetails(flightNum);
                pause();
                break;
            }
            
            case 7: {
                std::string flightNum;
                int status;
                
                std::cout << "Flight Number: "; std::cin >> flightNum;
                std::cout << "Status (0=Scheduled, 5=Delayed, 6=Cancelled): ";
                std::cin >> status;
                
                system.updateFlightStatus(flightNum, static_cast<FlightStatus>(status));
                pause();
                break;
            }
            
            default:
                std::cout << "Invalid choice!\n";
                pause();
        }
    }
}

void handlePassengerMenu(AirlineSystem& system) {
    int choice;
    
    while (true) {
        displayPassengerMenu();
        std::cin >> choice;
        
        if (choice == 0) break;
        
        switch (choice) {
            case 1: {
                std::string origin, dest, date;
                std::cout << "Origin (or press Enter for any): "; std::cin.ignore(); std::getline(std::cin, origin);
                std::cout << "Destination (or press Enter for any): "; std::getline(std::cin, dest);
                std::cout << "Date YYYY-MM-DD (or press Enter for any): "; std::getline(std::cin, date);
                
                auto results = system.searchFlights(origin, dest, date);
                std::cout << "\nFound " << results.size() << " flights:\n";
                for (const auto& flight : results) {
                    flight->displayInfo();
                    std::cout << "-----------------------------------\n";
                }
                pause();
                break;
            }
            
            case 2:
                system.displayAllFlights();
                pause();
                break;
                
            case 3: {
                std::string flightNum;
                int numSeats;
                
                std::cout << "Flight Number: "; std::cin >> flightNum;
                
                auto flight = system.getFlight(flightNum);
                if (flight) {
                    flight->displaySeatMap();
                    
                    std::cout << "Number of Seats: "; std::cin >> numSeats;
                    
                    std::vector<std::string> seats;
                    for (int i = 0; i < numSeats; i++) {
                        std::string seat;
                        std::cout << "Enter seat " << (i+1) << ": ";
                        std::cin >> seat;
                        seats.push_back(seat);
                    }
                    
                    auto reservation = system.createReservation(flightNum, seats);
                    if (reservation) {
                        std::cout << "\nProceed with payment of $" << reservation->getPayment().amount << "? (y/n): ";
                        char confirm;
                        std::cin >> confirm;
                        
                        if (confirm == 'y' || confirm == 'Y') {
                            reservation->confirmPayment();
                            std::cout << "Payment successful!\n";
                            reservation->displayInfo();
                        } else {
                            system.cancelReservation(reservation->getReservationId());
                            std::cout << "Booking cancelled.\n";
                        }
                    }
                }
                pause();
                break;
            }
            
            case 4:
                system.displayMyReservations();
                pause();
        }
    }
    
    return ;
}