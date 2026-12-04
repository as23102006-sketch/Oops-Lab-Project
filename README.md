# Passport Appointment Slot Manager

## About the Project

This is a console-based C++ project made as a second-year engineering student project.
It demonstrates basic Object-Oriented Programming concepts through a simple passport
office appointment slot management system.

The program allows users to book, cancel, search, and view appointment slots.

## Main Features

- Book an appointment for an applicant.
- Cancel an existing appointment using its appointment number.
- Search for a booked appointment.
- Display the daily schedule counter-wise.
- Display all available appointment slots.
- Check for already-booked slots.
- Prevent duplicate bookings for the same applicant.
- Validate applicant information.
- Generate appointment numbers automatically.

## Concepts Used

- Classes and Objects
- Encapsulation
- Constructors
- Static Data Members
- Arrays of Objects
- Exception Handling
- Functions
- Input Validation

## Software Requirements

- C++ compiler (GCC, MinGW, or a compatible compiler)
- C++17 support
- Windows, Linux, or macOS

## Project Files

```text
Passport-Appointment-Slot-Manager/
|
|-- main.cpp
|-- README.md
|-- .gitignore
```

## How to Compile

Open a terminal in the project folder and run:

```bash
g++ main.cpp -o passport -std=c++17
```

## How to Run

**Windows:**

```bash
passport.exe
```

**Linux / macOS:**

```bash
./passport
```

## Appointment Slot Details

- Number of counters: 3
- Slots at each counter: 8
- Available time slots: 09:00 AM to 04:00 PM
- First appointment number: 1001

## Important Note

This is an educational project and is not connected to the official Passport Seva
system or any government database. Appointment information is stored in program
memory, so the records are cleared when the application is closed.

## Author

Second-year student project - C++ Object-Oriented Programming.

## License

For educational and learning purposes.
