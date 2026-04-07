//Server project
//Yomna Mohamed - 221005448
//Toqa Hossam - 221004061
//Ledia Joseph - 221005568

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <queue>
#include <vector>

struct comp {
    bool available = 0; //To indicate if it's available to take a task at the moment or if it's already processing one.
    int time;           //The time of the task that it is processing.
};

struct Task {
    int task_time;
    int arrival_time; //We will use it to help in knowing how much the task waited in queue
};

//to compute the exponential probability density function with average time = 3 sec
float exponential(float time) {
    return -3 * log(time);
}

float rand_with_cpu_time() {
    LARGE_INTEGER frequency, counter;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&counter);

    // Use the low 32 bits of counter as seed
    //We use seed to generate different sequence of random numbers
    srand((unsigned int)(counter.LowPart));

    return rand() / (float)RAND_MAX;
    //rand() generated a random integer between 0 and RAND_MAX
    //We divide by RAND_MAX to a value between 0 and 1.
}

int main() {
    int comp1_tasks = 0;
    int comp2_tasks = 0;

    float t = rand_with_cpu_time();  //generate a random number from 0 to 1
    float interarrival_time = (int)exponential(t);

    comp comp1 = { 0, 0 };
    comp comp2 = { 0, 0 };

    std::queue<Task> q;
    std::vector<int> waiting_times;

    //Variables to present the statistics at the end
    int total_tasks = 0;
    int tasks_served_immediately = 0;
    int total_queued_tasks = 0;
    int max_queue_length = 0;
    int comp1_idle_time = 0;
    int comp2_idle_time = 0;
    int comp1_work_time = 0;
    int comp2_work_time = 0;

    int current_time = 0;
    int seconds = 6 * 60 * 60;

    for (int i = 0; i < seconds; i++) {
        current_time = i;

        if (comp1.time != 0) { //Lw el task elly d5lt lel computer el time bta3ha lesa mwslsh le 0 (lesa m5lstsh) yb2a nn2s mn el timer
            comp1.time--;
            if (comp1.time == 0) comp1.available = 0; //If the computer has finished the task then we will mark it as available again
        }
        if (comp2.time != 0) {
            comp2.time--;
            if (comp2.time == 0) comp2.available = 0;
        }

        if (interarrival_time > 0) //decrement the interarrival time for the task to arrive
            interarrival_time--;

        float task_time = 0;
        if (interarrival_time <= 0) {  //The task arrived
            t = rand_with_cpu_time();
            interarrival_time = (int)exponential(t);
            task_time = ceil(rand_with_cpu_time() * 5); // Random task time between 1 and 5

            printf("Arrived task = %f\n", task_time);
            total_tasks++;

            //Mn hena hnbd2 nshoof el task elly gt htroo7 feen
            if (comp1.available == 0 && comp2.available == 0 && q.empty()) {
                if (comp1_tasks <= comp2_tasks) { //To ensure that the tasks are distributed evenly to the two computers
                    comp1.available = 1;
                    comp1.time = task_time;
                    comp1_tasks++;
                }
                else {
                    comp2.available = 1;
                    comp2.time = task_time;
                    comp2_tasks++;
                }
                tasks_served_immediately++;
            }
            else if (comp1.available == 0 && q.empty()) {
                comp1.available = 1;
                comp1.time = task_time;
                comp1_tasks++;
                tasks_served_immediately++;
            }
            else if (comp2.available == 0 && q.empty()) {
                comp2.available = 1;
                comp2.time = task_time;
                comp2_tasks++;
                tasks_served_immediately++;
            }
            else { //If there is no available computers OR there is task(s) waiting in the queue -> Put this task in the queue
                Task new_task;
                new_task.task_time = task_time;
                new_task.arrival_time = current_time; //Store the arrival time of this task to help determine its waiting time in the queue.
                q.push(new_task);
                total_queued_tasks++;
            }
        }

        if (comp1.available == 0 && comp2.available == 0 && !q.empty()) {
            if (comp1_tasks <= comp2_tasks) { //To ensure that the tasks are distributed evenly to the two computers
                Task queued_task = q.front();
                q.pop();
                int wait_time = current_time - queued_task.arrival_time;
                waiting_times.push_back(wait_time);
                comp1.time = queued_task.task_time;
                comp1_tasks++;
                comp1.available = 1;
            }
            else {
                Task queued_task = q.front();
                q.pop();
                int wait_time = current_time - queued_task.arrival_time;
                waiting_times.push_back(wait_time);
                comp2.time = queued_task.task_time;
                comp2_tasks++;
                comp2.available = 1;
            }
        }

        //If computer 1 is available and there is a task waiting in the queue we get it out using FIFO.
        if (comp1.time == 0 && !q.empty()) {
            Task queued_task = q.front();
            q.pop();
            int wait_time = current_time - queued_task.arrival_time; //Calculate the waiting time of the task in queue
            waiting_times.push_back(wait_time);
            comp1.time = queued_task.task_time;
            comp1_tasks++;
            comp1.available = 1;
        }

        //If computer 2 is available and there is a task waiting in the queue we get it out using FIFO.
        if (comp2.time == 0 && !q.empty()) {
            Task queued_task = q.front();
            q.pop();
            int wait_time = current_time - queued_task.arrival_time;
            waiting_times.push_back(wait_time);
            comp2.time = queued_task.task_time;
            comp2_tasks++;
            comp2.available = 1;
        }

        if (comp1.time == 0) comp1_idle_time++;
        else comp1_work_time++;

        if (comp2.time == 0) comp2_idle_time++;
        else comp2_work_time++;

        if (q.size() > max_queue_length)
            max_queue_length = q.size();

        //Print the status of the computers and tasks every iteration (second).
        printf("Availability of comp1: %d\nAvailability of comp2: %d\n", comp1.available, comp2.available);
        if (comp1.available == 1)
            printf("Remaining time of the task in comp1: %d\n", comp1.time);
        if (comp2.available == 1)
            printf("Remaining time of the task in comp2: %d\n", comp2.time);

        printf("The remaining tasks in the queue: %d\n\n\n", q.size());

    }


    float comp1_utilization = comp1_work_time / (float)seconds;
    float comp2_utilization = comp2_work_time / (float)seconds;

    printf("\n===== SIMULATION RESULTS =====\n");
    printf("Total tasks arrived: %d\n", total_tasks);
    printf("Tasks served immediately: %d\n", tasks_served_immediately);
    printf("Tasks queued: %d\n", total_queued_tasks);
    printf("Maximum queue length: %d\n", max_queue_length);
    printf("Computer 1 Utilization: %.2f%%\n", comp1_utilization * 100);
    printf("Computer 2 Utilization: %.2f%%\n", comp2_utilization * 100);
    printf("Computer 1 Idle Time: %d seconds\n", comp1_idle_time);
    printf("Computer 2 Idle Time: %d seconds\n", comp2_idle_time);

    printf("\nQueued Task Waiting Times:\n");
    int sum_waiting = 0;
    for (int i = 0; i < waiting_times.size(); i++) {
        //printf("Task %d waited %d seconds\n", i + 1, waiting_times[i]); //Uncomment to see the waiting time of each task
        sum_waiting += waiting_times[i];
    }
    if (!waiting_times.empty()) {
        float avg_wait = (float)sum_waiting / waiting_times.size();
        printf("Average waiting time: %f seconds\n", avg_wait);
        printf("sum waiting time: %.d seconds\n", sum_waiting);
    }

    printf("================================\n");

    return 0;
}
