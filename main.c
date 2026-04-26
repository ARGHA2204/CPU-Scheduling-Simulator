#include <stdio.h>

struct Process {
    int id, arrival, burst, remaining, waiting, turnaround;
};

void fcfs(struct Process p[], int n) {
    int time = 0;

    printf("\n--- FCFS Scheduling ---\n");

    for (int i = 0; i < n; i++) {
        if (time < p[i].arrival)
            time = p[i].arrival;

        p[i].waiting = time - p[i].arrival;
        time += p[i].burst;
        p[i].turnaround = p[i].waiting + p[i].burst;
    }

    printf("ID\tAT\tBT\tWT\tTAT\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n",
               p[i].id, p[i].arrival, p[i].burst,
               p[i].waiting, p[i].turnaround);
    }
}

void roundRobin(struct Process p[], int n, int quantum) {
    int time = 0, done;
    printf("\n--- Round Robin ---\n");

    for (int i = 0; i < n; i++)
        p[i].remaining = p[i].burst;

    do {
        done = 1;
        for (int i = 0; i < n; i++) {
            if (p[i].remaining > 0) {
                done = 0;

                if (p[i].remaining > quantum) {
                    time += quantum;
                    p[i].remaining -= quantum;
                } else {
                    time += p[i].remaining;
                    p[i].waiting = time - p[i].arrival - p[i].burst;
                    p[i].remaining = 0;
                    p[i].turnaround = p[i].waiting + p[i].burst;
                }
            }
        }
    } while (!done);

    printf("ID\tAT\tBT\tWT\tTAT\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n",
               p[i].id, p[i].arrival, p[i].burst,
               p[i].waiting, p[i].turnaround);
    }
}

int main() {
    int n, choice, quantum;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("Process %d Arrival Time: ", i + 1);
        scanf("%d", &p[i].arrival);
        printf("Process %d Burst Time: ", i + 1);
        scanf("%d", &p[i].burst);
    }

    printf("\nChoose Algorithm:\n");
    printf("1. FCFS\n2. Round Robin\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        fcfs(p, n);
    } else if (choice == 2) {
        printf("Enter Time Quantum: ");
        scanf("%d", &quantum);
        roundRobin(p, n, quantum);
    } else {
        printf("Invalid choice.\n");
    }

    return 0;
}