
#include <stdio.h>
#include <string.h>

#define MAX 100

struct Activity {
    int id;
    char name[50];
    char type[20];
    int day;
    int hour;
    int minute;
    int completed;
};

struct Activity activities[MAX];
int count = 0;

// Function to add an activity
void addActivity() {
    if (count >= MAX) {
        printf("Planner is full!\n");
        return;
    }

    activities[count].id = count + 1;

    printf("\nEnter activity name: ");
    scanf(" %49[^\n]", activities[count].name);

    printf("Enter type (Class/Task/Exam): ");
    scanf("%19s", activities[count].type);

    printf("Enter day (1=Monday to 7=Sunday): ");
    scanf("%d", &activities[count].day);

    printf("Enter hour (0-23): ");
    scanf("%d", &activities[count].hour);

    printf("Enter minute (0-59): ");
    scanf("%d", &activities[count].minute);

    activities[count].completed = 0;

    count++;

    printf("\nActivity added successfully!\n");
}

// Function to display today's agenda
void todaysAgenda() {
    int day, i, j;
    struct Activity temp;

    printf("\nEnter today's day (1-7): ");
    scanf("%d", &day);

    // Sort activities by time
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {

            if (activities[i].day == day &&
                activities[j].day == day) {

                if (activities[i].hour > activities[j].hour ||
                   (activities[i].hour == activities[j].hour &&
                    activities[i].minute > activities[j].minute)) {

                    temp = activities[i];
                    activities[i] = activities[j];
                    activities[j] = temp;
                }
            }
        }
    }

    printf("\n--- Today's Agenda ---\n");

    for (i = 0; i < count; i++) {
        if (activities[i].day == day) {
            printf("%02d:%02d - %s (%s) - %s\n",
                activities[i].hour,
                activities[i].minute,
                activities[i].name,
                activities[i].type,
                activities[i].completed ? "Done" : "Pending");
        }
    }
}

// Function to mark a task as completed
void completeTask() {
    int id, i;

    printf("\nEnter activity ID: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (activities[i].id == id) {
            activities[i].completed = 1;
            printf("Activity marked as completed!\n");
            return;
        }
    }

    printf("Activity not found!\n");
}

// Function to display weekly activities
void weeklyPlanner() {
    int i, day, total;

    printf("\n--- Weekly Planner ---\n");

    for (day = 1; day <= 7; day++) {
        total = 0;

        printf("\nDay %d:\n", day);

        for (i = 0; i < count; i++) {
            if (activities[i].day == day) {
                printf("  %s - %s\n",
                    activities[i].name,
                    activities[i].type);

                total++;
            }
        }

        printf("Total activities: %d\n", total);

        if (total > 3) {
            printf("WARNING: Too many activities today!\n");
        }
    }
}

// Main function
int main() {
    int choice;

    do {
        printf("\n===== STUDENT PLANNER =====\n");
        printf("1. Add Class, Task or Exam\n");
        printf("2. Today's Agenda\n");
        printf("3. Mark Activity as Done\n");
        printf("4. Weekly Planner\n");
        printf("5. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addActivity();
                break;

            case 2:
                todaysAgenda();
                break;

            case 3:
                completeTask();
                break;

            case 4:
                weeklyPlanner();
                break;

            case 5:
                printf("Thank you for using Student Planner!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 5);

    return 0;
}
