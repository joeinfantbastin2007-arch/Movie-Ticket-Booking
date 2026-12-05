/*
 * Movie Ticket Booking Simulator
 * DSA Experiential Learning Mini-Project
 *
 * Data structures used:
 *   1. 2D array  : seats[ROWS][COLS]   -> theatre seating plan
 *                  (0 = available, otherwise stores the booking ID)
 *   2. Structure : Booking             -> one confirmed ticket
 *   3. 1D array  : bookings[]          -> array of Booking structures
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ROWS 5                          /* rows A to E            */
#define COLS 6                          /* seats 1 to 6 per row   */
#define MAX_BOOKINGS (ROWS * COLS)      /* at most one per seat   */
#define MAX_PER_TRANSACTION 4           /* tickets in one booking */
#define INPUT_LEN 100
#define FIRST_BOOKING_ID 1001
#define MOVIE_NAME "Space Odyssey"
#define SHOW_TIME "6:30 PM"

/* Structure holding the details of one confirmed ticket */
typedef struct {
    int bookingId;
    int row;                            /* 0 = A, 1 = B, ... */
    int col;                            /* 0 = seat 1, ...   */
    int price;
} Booking;

/* Global data */
int seats[ROWS][COLS];                  /* 0 = free, else booking ID */
Booking bookings[MAX_BOOKINGS];         /* list of active bookings   */
int bookingCount = 0;                   /* number of active bookings */
int nextBookingId = FIRST_BOOKING_ID;   /* booking ID counter        */
const int rowPrice[ROWS] = {250, 250, 200, 200, 150};

/* ---------- Input helper functions ---------- */

/* Reads one line from the keyboard safely (removes the newline). */
void readLine(char *buffer, int size)
{
    int len, ch;

    if (fgets(buffer, size, stdin) == NULL) {
        printf("\nInput ended. Exiting program.\n");
        exit(0);
    }
    len = (int)strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        /* line was longer than the buffer: discard the rest */
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
    }
}

/* Keeps asking until the user enters an integer between min and max. */
int readInt(const char *prompt, int min, int max)
{
    char line[INPUT_LEN];
    int value;
    char extra;

    while (1) {
        printf("%s", prompt);
        readLine(line, INPUT_LEN);
        if (sscanf(line, "%d %c", &value, &extra) == 1 &&
            value >= min && value <= max) {
            return value;
        }
        printf("Invalid input. Enter a number between %d and %d.\n", min, max);
    }
}

/* Asks a yes/no question. Returns 1 for yes, 0 for no. */
int readYesNo(const char *prompt)
{
    char line[INPUT_LEN];

    while (1) {
        printf("%s", prompt);
        readLine(line, INPUT_LEN);
        if (line[0] != '\0' && line[1] == '\0') {
            if (line[0] == 'y' || line[0] == 'Y') return 1;
            if (line[0] == 'n' || line[0] == 'N') return 0;
        }
        printf("Please enter y or n.\n");
    }
}

/* Converts text such as "B3" into row and column indexes.
 * Returns 1 if the seat is valid, 0 otherwise. */
int parseSeat(const char *input, int *row, int *col)
{
    char letter, extra;
    int number;

    if (sscanf(input, " %c%d %c", &letter, &number, &extra) != 2) {
        return 0;
    }
    letter = (char)toupper((unsigned char)letter);
    if (letter < 'A' || letter >= 'A' + ROWS) return 0;
    if (number < 1 || number > COLS) return 0;

    *row = letter - 'A';
    *col = number - 1;
    return 1;
}

/* ---------- Core functions ---------- */

/* Marks every seat as available and clears the booking list. */
void initTheatre(void)
{
    int r, c;

    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            seats[r][c] = 0;
        }
    }
    bookingCount = 0;
}

/* Returns a new unique booking ID (IDs are never reused). */
int generateBookingId(void)
{
    return nextBookingId++;
}

/* Counts seats that are still free. */
int countAvailable(void)
{
    int r, c, count = 0;

    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            if (seats[r][c] == 0) count++;
        }
    }
    return count;
}

/* Linear search: returns index of the booking with this ID, or -1. */
int findBookingById(int id)
{
    int i;

    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].bookingId == id) return i;
    }
    return -1;
}

/* Prints the seating plan. [ ] = available, [X] = occupied. */
void displaySeats(void)
{
    int r, c;

    printf("\n========== %s | %s ==========\n", MOVIE_NAME, SHOW_TIME);
    printf("\n            ####  SCREEN  ####\n\n");
    printf("     ");
    for (c = 0; c < COLS; c++) {
        printf("  %d  ", c + 1);
    }
    printf("\n");
    for (r = 0; r < ROWS; r++) {
        printf("  %c  ", 'A' + r);
        for (c = 0; c < COLS; c++) {
            printf(" %s ", seats[r][c] == 0 ? "[ ]" : "[X]");
        }
        printf("  Rs.%d\n", rowPrice[r]);
    }
    printf("\n[ ] = Available    [X] = Occupied\n");
    printf("Price per seat: Rows A-B Rs.250 | Rows C-D Rs.200 | Row E Rs.150\n");
}

/* Prints one booking in a readable format. */
void printBookingDetails(const Booking *b)
{
    printf("  Booking ID : %d\n", b->bookingId);
    printf("  Movie      : %s (%s)\n", MOVIE_NAME, SHOW_TIME);
    printf("  Seat       : %c%d\n", 'A' + b->row, b->col + 1);
    printf("  Price      : Rs.%d\n", b->price);
}

/* Option 6: lists available and occupied seats with counts. */
void displaySeatStatus(void)
{
    int r, c;
    int available = countAvailable();

    printf("\nAvailable seats (%d): ", available);
    if (available == 0) printf("None");
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            if (seats[r][c] == 0) printf("%c%d ", 'A' + r, c + 1);
        }
    }

    printf("\nOccupied seats (%d): ", ROWS * COLS - available);
    if (available == ROWS * COLS) printf("None");
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            if (seats[r][c] != 0) printf("%c%d ", 'A' + r, c + 1);
        }
    }
    printf("\n");
}

/* Option 2: books one or more seats. */
void bookTickets(void)
{
    char seatText[INPUT_LEN];
    char prompt[INPUT_LEN];
    int available = countAvailable();
    int maxTickets, numTickets, i;
    int row = 0, col = 0;
    int stopped = 0, booked = 0, total = 0;
    Booking *b;

    if (available == 0) {
        printf("\nSorry, the show is housefull. No seats available.\n");
        return;
    }

    maxTickets = (available < MAX_PER_TRANSACTION) ? available
                                                   : MAX_PER_TRANSACTION;
    sprintf(prompt, "How many tickets (1-%d)? ", maxTickets);
    numTickets = readInt(prompt, 1, maxTickets);

    displaySeats();

    for (i = 1; i <= numTickets && !stopped; i++) {
        while (1) {
            printf("Ticket %d of %d - enter seat (e.g. B3) or 0 to stop: ",
                   i, numTickets);
            readLine(seatText, INPUT_LEN);

            if (seatText[0] == '0' && seatText[1] == '\0') {
                stopped = 1;
                break;
            }
            if (!parseSeat(seatText, &row, &col)) {
                printf("Invalid seat. Use row A-%c and seat number 1-%d (e.g. B3).\n",
                       'A' + ROWS - 1, COLS);
                continue;
            }
            if (seats[row][col] != 0) {
                printf("Seat %c%d is already booked. Choose another seat.\n",
                       'A' + row, col + 1);
                continue;
            }
            break;
        }

        if (!stopped) {
            /* store the booking and mark the seat as occupied */
            b = &bookings[bookingCount];
            b->bookingId = generateBookingId();
            b->row = row;
            b->col = col;
            b->price = rowPrice[row];
            seats[row][col] = b->bookingId;
            bookingCount++;

            printf("Booked seat %c%d | Booking ID %d | Rs.%d\n",
                   'A' + row, col + 1, b->bookingId, b->price);
            total += b->price;
            booked++;
        }
    }

    if (booked > 0) {
        printf("\nTickets booked: %d | Total price: Rs.%d\n", booked, total);
    } else {
        printf("\nNo tickets were booked.\n");
    }
}

/* Option 3: cancels the booking of a seat. */
void cancelBooking(void)
{
    char seatText[INPUT_LEN];
    int row, col, id, index, i;

    printf("Enter seat to cancel (e.g. B3): ");
    readLine(seatText, INPUT_LEN);

    if (!parseSeat(seatText, &row, &col)) {
        printf("Invalid seat. Use row A-%c and seat number 1-%d (e.g. B3).\n",
               'A' + ROWS - 1, COLS);
        return;
    }

    id = seats[row][col];
    if (id == 0) {
        printf("Seat %c%d is not booked. Nothing to cancel.\n",
               'A' + row, col + 1);
        return;
    }

    index = findBookingById(id);
    if (index == -1) {
        printf("Error: booking record not found.\n");
        return;
    }

    printf("Booking to be cancelled:\n");
    printBookingDetails(&bookings[index]);
    if (!readYesNo("Confirm cancellation (y/n)? ")) {
        printf("Cancellation aborted.\n");
        return;
    }

    printf("Booking %d cancelled. Refund amount: Rs.%d\n",
           bookings[index].bookingId, bookings[index].price);

    /* delete the record: shift later records one place to the left */
    for (i = index; i < bookingCount - 1; i++) {
        bookings[i] = bookings[i + 1];
    }
    bookingCount--;
    seats[row][col] = 0;               /* seat becomes available again */
}

/* Option 4: shows all active bookings and the total amount. */
void viewBookings(void)
{
    int i, total = 0;

    if (bookingCount == 0) {
        printf("\nNo bookings yet.\n");
        return;
    }

    printf("\n%-10s %-6s %s\n", "BookingID", "Seat", "Price");
    printf("------------------------------\n");
    for (i = 0; i < bookingCount; i++) {
        printf("%-10d %c%-5d Rs.%d\n",
               bookings[i].bookingId,
               'A' + bookings[i].row, bookings[i].col + 1,
               bookings[i].price);
        total += bookings[i].price;
    }
    printf("------------------------------\n");
    printf("Total bookings: %d | Total amount: Rs.%d\n", bookingCount, total);
}

/* Option 5: search by booking ID. */
void searchById(void)
{
    int id = readInt("Enter booking ID to search: ", 1, 999999);
    int index = findBookingById(id);

    if (index == -1) {
        printf("No booking found with ID %d.\n", id);
    } else {
        printf("Booking found:\n");
        printBookingDetails(&bookings[index]);
    }
}

void showMenu(void)
{
    printf("\n=========== MOVIE TICKET BOOKING SIMULATOR ===========\n");
    printf(" 1. Display seating arrangement\n");
    printf(" 2. Book tickets\n");
    printf(" 3. Cancel booking\n");
    printf(" 4. View all bookings\n");
    printf(" 5. Search booking by booking ID\n");
    printf(" 6. Display available and occupied seats\n");
    printf(" 7. Exit\n");
    printf("======================================================\n");
}

int main(void)
{
    int choice;

    initTheatre();

    do {
        showMenu();
        choice = readInt("Enter your choice (1-7): ", 1, 7);

        switch (choice) {
            case 1: displaySeats();        break;
            case 2: bookTickets();         break;
            case 3: cancelBooking();       break;
            case 4: viewBookings();        break;
            case 5: searchById();          break;
            case 6: displaySeatStatus();   break;
            case 7: printf("Thank you. Goodbye!\n"); break;
        }
    } while (choice != 7);

    return 0;
}
