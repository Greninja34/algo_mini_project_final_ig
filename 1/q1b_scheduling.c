#include <stdio.h>
#include <stdlib.h>

// Job structure
typedef struct {
    int id;
    int processing_time;
    int deadline;
} Job;

// Comparator function to sort jobs by earliest deadline
int compareJobs(const void *a, const void *b) {
    Job *jobA = (Job *)a;
    Job *jobB = (Job *)b;
    return (jobA->deadline - jobB->deadline);
}

// Function to schedule jobs and calculate max latency
void scheduleJobs(Job jobs[], int n) {
    // Sort jobs by Earliest Deadline First
    qsort(jobs, n, sizeof(Job), compareJobs);

    int current_time = 0;
    int max_latency = 0;

    printf("Scheduled Order:\n");
    printf("ID\tProc_Time\tDeadline\tFinish_Time\tLatency\n");
    
    for (int i = 0; i < n; i++) {
        current_time += jobs[i].processing_time;
        int latency = current_time - jobs[i].deadline;
        if (latency < 0) {
            latency = 0; // Negative latency means completed before deadline
        }
        
        if (latency > max_latency) {
            max_latency = latency;
        }
        
        printf("%d\t%d\t\t%d\t\t%d\t\t%d\n", jobs[i].id, jobs[i].processing_time, 
                                             jobs[i].deadline, current_time, latency);
    }
    
    printf("\nMaximum Latency = %d\n", max_latency);
}

int main() {
    printf("--- Q1(b) Job Scheduling (Earliest Deadline First) ---\n");
    
    Job jobs[] = {
        {1, 3, 6},
        {2, 2, 8},
        {3, 1, 9},
        {4, 4, 9},
        {5, 3, 14}
    };
    int n = sizeof(jobs) / sizeof(jobs[0]);

    scheduleJobs(jobs, n);

    return 0;
}
