#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_SIZE 100
#define INPUT_SIZE 50

/*
 * LARGE-SCALE SEATING ARRANGEMENT ANALYZER
 * Student: Faheem Khan
 * ID: 25EACAD030
 * Concepts: 2D Array and Sparse Matrix
 */

static char *read_line(const char *prompt, char *buffer, size_t size)
{
    for (;;) {
        printf("%s", prompt);

        if (fgets(buffer, (int)size, stdin) == NULL)
            return NULL;

        size_t length = strlen(buffer);

        if (length > 0 && buffer[length - 1] == '\n') {
            buffer[length - 1] = '\0';
            return buffer;
        }

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard the rest of an overlong input line. */
        }

        if (length < size - 1)
            return buffer;

        puts("Input is too long. Please try again.");
    }
}

static int read_integer(const char *prompt, int minimum, int maximum)
{
    char line[INPUT_SIZE];

    for (;;) {
        char *end;
        read_line(prompt, line, sizeof line);

        if (feof(stdin))
            return -1;

        errno = 0;
        long value = strtol(line, &end, 10);

        while (*end == ' ' || *end == '\t')
            ++end;

        if (line[0] != '\0' && *end == '\0' && errno != ERANGE &&
            value >= minimum && value <= maximum) {
            return (int)value;
        }

        printf("Please enter a whole number from %d to %d.\n",
               minimum, maximum);
    }
}

static void print_header(void)
{
    puts("\n+--------------------------------------------------------------+");
    puts("|          LARGE-SCALE SEATING ARRANGEMENT ANALYZER           |");
    puts("|                 2D ARRAY  +  SPARSE MATRIX                  |");
    puts("|               FAHEEM KHAN  |  25EACAD030                    |");
    puts("+--------------------------------------------------------------+");
}

static void display_seating(char **seats, int rows, int columns)
{
    puts("\n                         FRONT / SCREEN");
    puts("               . = Available     X = Reserved\n");

    printf("             ");
    for (int column = 1; column <= columns; ++column)
        printf("%4d", column);
    putchar('\n');

    for (int row = 0; row < rows; ++row) {
        printf("Row %3d      ", row + 1);

        for (int column = 0; column < columns; ++column)
            printf("  %c ", seats[row][column] ? 'X' : '.');

        putchar('\n');
    }
}

static void reserve_seat(char **seats, int rows, int columns)
{
    int row = read_integer("Enter row number: ", 1, rows);
    if (row < 1)
        return;

    int column = read_integer("Enter seat number: ", 1, columns);
    if (column < 1)
        return;

    if (seats[row - 1][column - 1]) {
        printf("Seat R%d-S%d is already reserved.\n", row, column);
    } else {
        seats[row - 1][column - 1] = 1;
        printf("Seat R%d-S%d reserved successfully.\n", row, column);
    }
}

static void cancel_reservation(char **seats, int rows, int columns)
{
    int row = read_integer("Enter row number: ", 1, rows);
    if (row < 1)
        return;

    int column = read_integer("Enter seat number: ", 1, columns);
    if (column < 1)
        return;

    if (!seats[row - 1][column - 1]) {
        printf("Seat R%d-S%d is already available.\n", row, column);
    } else {
        seats[row - 1][column - 1] = 0;
        printf("Reservation for R%d-S%d cancelled.\n", row, column);
    }
}

static void sparse_matrix_report(char **seats, int rows, int columns)
{
    int *reserved_per_row = calloc((size_t)rows, sizeof *reserved_per_row);

    if (reserved_per_row == NULL) {
        puts("Unable to create the seating report.");
        return;
    }

    size_t total_seats = (size_t)rows * (size_t)columns;
    size_t reserved_seats = 0;

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (seats[row][column]) {
                ++reserved_seats;
                ++reserved_per_row[row];
            }
        }
    }

    puts("\n+------------------- SEATING REPORT --------------------------+");
    printf("| Total seats: %-47zu|\n", total_seats);
    printf("| Reserved:   %-47zu|\n", reserved_seats);
    printf("| Available:  %-47zu|\n", total_seats - reserved_seats);
    printf("| Occupancy:  %-46.1f%%|\n",
           100.0 * (double)reserved_seats / (double)total_seats);
    puts("+-------------------------------------------------------------+");

    puts("\nSparse list of reserved seats (row, seat):");

    if (reserved_seats == 0) {
        puts("  No seats are reserved.");
    } else {
        int printed = 0;

        for (int row = 0; row < rows; ++row) {
            for (int column = 0; column < columns; ++column) {
                if (seats[row][column]) {
                    printf("  (%d, %d)", row + 1, column + 1);

                    if (++printed % 6 == 0)
                        putchar('\n');
                }
            }
        }

        if (printed % 6 != 0)
            putchar('\n');
    }

    puts("\nAvailability by row:");
    for (int row = 0; row < rows; ++row) {
        printf("  Row %d: %d reserved, %d available\n",
               row + 1,
               reserved_per_row[row],
               columns - reserved_per_row[row]);
    }

    free(reserved_per_row);
}

int main(void)
{
    print_header();
    puts("Create a hall with up to 100 rows and 50 seats per row.");

    int rows = read_integer("Number of rows: ", 1, MAX_SIZE);
    if (rows < 1)
        return 0;

    int columns = read_integer("Seats per row: ", 1, MAX_SIZE);
    if (columns < 1)
        return 0;

    /* Dynamically allocate the 2D seating array. */
    char **seats = calloc((size_t)rows, sizeof *seats);

    if (seats == NULL) {
        fprintf(stderr, "Could not allocate the seating arrangement.\n");
        return 1;
    }

    for (int row = 0; row < rows; ++row) {
        seats[row] = calloc((size_t)columns, sizeof **seats);

        if (seats[row] == NULL) {
            fprintf(stderr, "Could not allocate row %d.\n", row + 1);

            for (int allocated = 0; allocated < row; ++allocated)
                free(seats[allocated]);

            free(seats);
            return 1;
        }
    }

    int choice;

    do {
        puts("\n-------------------------- MENU ------------------------------");
        puts("  1. View seating arrangement");
        puts("  2. Reserve a seat");
        puts("  3. Cancel a reservation");
        puts("  4. Show sparse matrix report");
        puts("  5. Exit");
        puts("--------------------------------------------------------------");

        choice = read_integer("Choose an option (1-5): ", 1, 5);

        switch (choice) {
            case 1:
                display_seating(seats, rows, columns);
                break;
            case 2:
                reserve_seat(seats, rows, columns);
                break;
            case 3:
                cancel_reservation(seats, rows, columns);
                break;
            case 4:
                sparse_matrix_report(seats, rows, columns);
                break;
            case 5:
                puts("Thank you for using the Seating Analyzer. Goodbye!");
                break;
        }
    } while (choice >= 1 && choice <= 4);

    for (int row = 0; row < rows; ++row)
        free(seats[row]);

    free(seats);

    return 0;
}