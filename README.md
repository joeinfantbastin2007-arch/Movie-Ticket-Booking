# Movie Ticket Booking Simulator (C)

A beginner-friendly, menu-driven, console-based movie ticket booking simulator written in standard C.
Built as a DSA (Data Structures and Applications, 1BCS305) Experiential Learning mini-project at AMC Engineering College, Bengaluru.

## Features

- Display the theatre seating arrangement (5 rows x 6 seats, rows A to E)
- Book up to 4 tickets in one transaction; occupied seats cannot be booked again
- Cancel a booking by seat number (the seat becomes available again)
- View all bookings with the total amount
- Search a booking by booking ID
- Display available and occupied seats with counts
- Row-wise ticket price (Rows A-B Rs.250, Rows C-D Rs.200, Row E Rs.150)
- Unique booking ID for every ticket (starts at 1001, never reused)
- Input validation for every user input

## Data structures used

| Data structure | Used for |
|---|---|
| 2D array `seats[5][6]` | Theatre seating plan (0 = free, otherwise the booking ID) |
| Structure `Booking` | One ticket: booking ID, row, column, price |
| Array of structures `bookings[30]` | List of all active bookings |

## How to compile and run

```
gcc movie_ticket_booking.c -o movie_ticket_booking
./movie_ticket_booking
```

On Windows the program is run as `movie_ticket_booking.exe`.

## Menu

```
1. Display seating arrangement
2. Book tickets
3. Cancel booking
4. View all bookings
5. Search booking by booking ID
6. Display available and occupied seats
7. Exit
```

## Team

1.Joe Infant Bastin R
2.Hitesh H
3.Dheeraj.G
4.Aaran Nadaf
