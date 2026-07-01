#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

#define MAX_SEATS 10

struct Ticket
{
    int seat_no;
    char name[50];
    int age;
    char route[50];
};

void viewRoutes()
{
    printf("\n--- Available Routes ---\n");
    printf("1. Ahmedabad -> Mumbai\n");
    printf("2. Surat -> Delhi\n");
    printf("3. Vadodara -> Jaipur\n");
}

void viewAvailableSeats(int booked[])
{
    int i;
    printf("\n--- Available Seats (1 to 10) ---\n");
    for (i = 1; i <= MAX_SEATS; i++)
    {
	if (booked[i] == 0)
	    printf("Seat %d is available\n", i);
    }
}

void loadBookedSeats(int booked[])
{
    FILE *fp= fopen("ticket.txt", "r");
    struct Ticket t;
    char header1[100], header2[100];

    if (fp == NULL)
	return;

    fgets(header1, sizeof(header1), fp);
    fgets(header2, sizeof(header2), fp);

    while (fscanf(fp, "%d,%s,%d,%s\n", &t.seat_no, t.name, &t.age, t.route) != EOF) {
	booked[t.seat_no] = 1;
    }

    fclose(fp);
}

void bookSeat()
{
    struct Ticket t;
    int route;
    long size;
    int booked[MAX_SEATS + 1] = {0};
    FILE *fp;

    loadBookedSeats(booked);
    viewAvailableSeats(booked);
    viewRoutes();

    printf("\nEnter your name: ");
    scanf(" %s", t.name);

    printf("Enter your age: ");
    scanf("%d", &t.age);

    printf("Choose route (1-3): ");
    scanf("%d", &route);

    switch (route)
    {
	case 1: strcpy(t.route, "Ahmedabad to Mumbai"); break;
	case 2: strcpy(t.route, "Surat to Delhi"); break;
	case 3: strcpy(t.route, "Vadodara to Jaipur"); break;
	default: printf("Invalid route!\n"); return;
    }

    printf("Enter seat number (1-10): ");
    scanf("%d", &t.seat_no);

    if (t.seat_no < 1 || t.seat_no > MAX_SEATS || booked[t.seat_no])
    {
	printf("Seat already booked or invalid!\n");
	return;
    }

    fp = fopen("ticket.txt", "a+");
    if (fp == NULL)
    {
	printf("Error opening file!\n");
	return;
    }

    fseek(fp, 0, SEEK_END);
    size = ftell(fp);

    if (size == 0)
    {
	fprintf(fp, "Seat no,Name,Age,Route\n");
	fprintf(fp, "--------,----,---,-----\n");
    }


    fprintf(fp, "%d,%s,%d,%s\n", t.seat_no, t.name, t.age, t.route);
    fclose(fp);
    printf("✅ Ticket booked successfully!\n");
}

void cancelSeat()
{
    char line[100];
    int seat_to_cancel;
    struct Ticket t;
    int found = 0;

    FILE *fp = fopen("ticket.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (fp == NULL)
    {
	printf("No tickets found!\n");
	return;
    }


    fgets(line, sizeof(line), fp);
    fputs(line, temp);
    fgets(line, sizeof(line), fp);
    fputs(line, temp);

    printf("\nEnter seat number to cancel: ");
    scanf("%d", &seat_to_cancel);

    while (fscanf(fp, "%d,%s,%d,%s\n", &t.seat_no, t.name, &t.age, t.route) != EOF) {
	if (t.seat_no != seat_to_cancel)
	{
	    fprintf(temp, "%d,%s,%d,%s\n", t.seat_no, t.name, t.age, t.route);
	} else
	{
	    found = 1;
	}
    }

    fclose(fp);
    fclose(temp);
    remove("ticket.txt");
    rename("temp.txt", "ticket.txt");

    if (found)
	printf("Ticket cancelled for seat %d\n", seat_to_cancel);
    else
	printf("Seat not found or already empty!\n");
}

void showBill() {
    FILE *fp = fopen("ticket.txt", "r");
    struct Ticket t;
    char line[100];

    if (fp == NULL) {
	printf("No tickets booked yet.\n");
	return;
    }

    fgets(line, sizeof(line), fp);
    fgets(line, sizeof(line), fp);

    printf("\n--- Bill Summary ---\n");
    while (fscanf(fp, "%d,%s,%d,%s\n", &t.seat_no, t.name, &t.age, t.route) != EOF) {
	printf("Name: %s | Age: %d | Route: %s | Seat No: %d\n",
	       t.name, t.age, t.route, t.seat_no);
    }

    fclose(fp);
}

void main() {
    int choice;
    clrscr();

    do {
	printf("\n====== Railway Ticket Booking ======\n");
	printf("1. View Available Routes\n");
	printf("2. View Available Seats\n");
	printf("3. Book a Seat\n");
	printf("4. Cancel a Seat\n");
	printf("5. Show Bill\n");
	printf("6. Exit\n");
	printf("Enter your choice: ");
	scanf("%d", &choice);

	switch(choice) {
	    case 1: viewRoutes();
			break;
	    case 2: {
		int booked[MAX_SEATS + 1] = {0};
		loadBookedSeats(booked);
		viewAvailableSeats(booked);
		break;
	    }
	    case 3: bookSeat();
			break;
	    case 4: cancelSeat();
			break;
	    case 5: showBill();
			break;
	    case 6: printf("Thank you! Exiting...\n");
			break;
	    default: printf("Invalid choice! Try again.\n");
	}

    } while(choice != 6);

    getch();
}
