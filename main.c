
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int no, fare, seats;
    char route[40], time[20];
} Flight;

typedef struct {
    char name[40], contact[16];
    int age;
} Passenger;

union Contact {
    char phone[16];
    int id;
};

enum Status { CONFIRMED = 1 };

typedef struct {
    Passenger p;
    Flight f;
    union Contact c;
    int contactType, seats;
    enum Status status;
} Booking;

// Recursion
int totalFare(int n, int fare) {
    if (n == 0) return 0;
    return fare + totalFare(n - 1, fare);
}

// Pointer function
int bookSeats(int *available, int n) {
    if (n <= 0 || n > *available) return 0;
    *available -= n;
    return 1;
}

// Static variable
void attempts() {
    static int count = 0;
    printf("Booking attempt: %d\n", ++count);
}

int main() {
    Flight flights[3] = {
        {101, 4500, 10, "Delhi to Mumbai", "8:30 AM"},
        {205, 5200, 10, "Mumbai to Kolkata", "10:15 AM"},
        {310, 3900, 10, "Delhi to Chennai", "1:45 PM"}
    };

    Booking *b, *temp;
    int *fare, choice, i, count = 1;
    FILE *fp;

    // Dynamic memory allocation
    b = malloc(sizeof(Booking));

    if (b == NULL) return 1;

    printf("=== FLIGHT RESERVATION SYSTEM ===\n");

    for (i = 0; i < 3; i++)
        printf("%d. %s - Rs. %d\n", i + 1,
               flights[i].route, flights[i].fare);

    printf("Select flight: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 3) {
        printf("Invalid flight!");
        free(b);
        return 0;
    }

    b[0].f = flights[choice - 1];

    printf("Passenger name: ");
    scanf(" %39[^\n]", b[0].p.name);

    printf("Age: ");
    scanf("%d", &b[0].p.age);

    printf("Contact number: ");
    scanf("%15s", b[0].c.phone);

    b[0].contactType = 1;

    printf("Number of seats: ");
    scanf("%d", &b[0].seats);

    if (!bookSeats(&flights[choice - 1].seats, b[0].seats)) {
        printf("Invalid seat request!");
        free(b);
        return 0;
    }

    b[0].f = flights[choice - 1];
    b[0].status = CONFIRMED;
    attempts();

    // Reallocate memory for another booking if required
    printf("Add another booking? (1=Yes, 0=No): ");
    scanf("%d", &choice);

    if (choice == 1) {
        temp = realloc(b, 2 * sizeof(Booking));
        if (temp == NULL) {
            free(b);
            return 1;
        }
        b = temp;
        count = 2;

        printf("Enter second passenger name: ");
        scanf(" %39[^\n]", b[1].p.name);
        printf("Enter age: ");
        scanf("%d", &b[1].p.age);
        printf("Enter contact: ");
        scanf("%15s", b[1].c.phone);

        printf("Select flight (1-3): ");
        scanf("%d", &choice);

        if (choice < 1 || choice > 3) {
            free(b);
            return 0;
        }

        b[1].f = flights[choice - 1];
        b[1].contactType = 1;

        printf("Enter seats: ");
        scanf("%d", &b[1].seats);

        if (!bookSeats(&flights[choice - 1].seats,
                       b[1].seats)) {
            printf("Invalid seat request!");
            free(b);
            return 0;
        }

        b[1].f = flights[choice - 1];
        b[1].status = CONFIRMED;
        attempts();
    }

    // calloc and fare calculation
    fare = calloc(count, sizeof(int));

    if (fare == NULL) {
        free(b);
        return 1;
    }

    for (i = 0; i < count; i++) {
        fare[i] = totalFare(b[i].seats, b[i].f.fare);

        printf("\nPassenger: %s\n", b[i].p.name);
        printf("Flight: %s\n", b[i].f.route);
        printf("Departure: %s\n", b[i].f.time);
        printf("Total Fare: Rs. %d\n", fare[i]);
    }

    // Text file handling
    fp = fopen("booking.txt", "w");

    if (fp != NULL) {
        for (i = 0; i < count; i++)
            fprintf(fp, "%s - %s - Rs. %d\n",
                    b[i].p.name, b[i].f.route, fare[i]);
        fclose(fp);
    }

    // Binary file handling
    fp = fopen("booking.dat", "wb");

    if (fp != NULL) {
        fwrite(b, sizeof(Booking), count, fp);
        fclose(fp);
    }

    fp = fopen("booking.dat", "rb");

    if (fp != NULL) {
        fseek(fp, 0, SEEK_END);
        printf("\nFile size: %ld bytes\n", ftell(fp));
        rewind(fp);
        fread(b, sizeof(Booking), count, fp);
        fclose(fp);
    }

    free(fare);
    free(b);

    printf("\nBooking completed successfully!");

    return 0;
}
