#include <stdio.h>

#define TOTAL_SEATS 10

struct Reservation {
    int seatNumber;
    char passengerName[50];
    int age;
    int booked;
};

/* Show all seats */
void showSeats(struct Reservation seats[]) {
    int i;

    printf("\n--- Seat List ---\n");

    for (i = 0; i < TOTAL_SEATS; i++) {
        if (seats[i].booked == 1) {
            printf("Seat %d: Booked by %s, age %d\n",
                   seats[i].seatNumber,
                   seats[i].passengerName,
                   seats[i].age);
        } else {
            printf("Seat %d: Available\n", seats[i].seatNumber);
        }
    }
}

/* Book one seat */
void bookSeat(struct Reservation *seat) {
    if (seat->booked == 1) {
        printf("This seat is already booked.\n");
        return;
    }

    printf("Enter passenger first name (no spaces): ");
    scanf("%49s", seat->passengerName);

    printf("Enter passenger age: ");
    scanf("%d", &seat->age);

    seat->booked = 1;
    printf("Seat %d booked successfully.\n", seat->seatNumber);
}

/* Cancel one seat */
void cancelSeat(struct Reservation *seat) {
    if (seat->booked == 0) {
        printf("This seat is already available.\n");
        return;
    }

    seat->booked = 0;
    seat->passengerName[0] = '\0';
    seat->age = 0;

    printf("Booking for seat %d cancelled.\n", seat->seatNumber);
}

/* Read saved bookings from a file */
void loadBookings(struct Reservation seats[]) {
    FILE *file;
    int seatNumber;
    char name[50];
    int age;

    file = fopen("manifest.txt", "r");

    if (file == NULL) {
        /* The file may not exist on the first run. */
        return;
    }

    while (fscanf(file, "%d %49s %d", &seatNumber, name, &age) == 3) {
        if (seatNumber >= 1 && seatNumber <= TOTAL_SEATS) {
            seats[seatNumber - 1].booked = 1;
            seats[seatNumber - 1].age = age;
            snprintf(seats[seatNumber - 1].passengerName, 50, "%s", name);
        }
    }

    fclose(file);
}

/* Write current bookings to a file */
void saveBookings(struct Reservation seats[]) {
    FILE *file;
    int i;

    file = fopen("manifest.txt", "w");

    if (file == NULL) {
        printf("Could not save the bookings.\n");
        return;
    }

    for (i = 0; i < TOTAL_SEATS; i++) {
        if (seats[i].booked == 1) {
            fprintf(file, "%d %s %d\n",
                    seats[i].seatNumber,
                    seats[i].passengerName,
                    seats[i].age);
        }
    }

    fclose(file);
    printf("Bookings saved in manifest.txt.\n");
}

int main() {
    struct Reservation seats[TOTAL_SEATS];
    int i;
    int choice;
    int seatNumber;

    /* Give each seat its number and set it as available. */
    for (i = 0; i < TOTAL_SEATS; i++) {
        seats[i].seatNumber = i + 1;
        seats[i].booked = 0;
        seats[i].passengerName[0] = '\0';
        seats[i].age = 0;
    }

    loadBookings(seats);

    do {
        printf("\n=== Bus Reservation Menu ===\n");
        printf("1. Show seats\n");
        printf("2. Book a seat\n");
        printf("3. Cancel a booking\n");
        printf("4. Save and exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            showSeats(seats);
        } else if (choice == 2) {
            printf("Enter seat number (1-%d): ", TOTAL_SEATS);
            scanf("%d", &seatNumber);

            if (seatNumber >= 1 && seatNumber <= TOTAL_SEATS) {
                bookSeat(&seats[seatNumber - 1]);
            } else {
                printf("Invalid seat number.\n");
            }
        } else if (choice == 3) {
            printf("Enter seat number (1-%d): ", TOTAL_SEATS);
            scanf("%d", &seatNumber);

            if (seatNumber >= 1 && seatNumber <= TOTAL_SEATS) {
                cancelSeat(&seats[seatNumber - 1]);
            } else {
                printf("Invalid seat number.\n");
            }
        } else if (choice != 4) {
            printf("Invalid menu choice.\n");
        }
    } while (choice != 4);

    saveBookings(seats);
    return 0;
}