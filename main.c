#include <stdio.h>

//Process 구조체 정의
typedef struct {
    int pid;        // 프로세스 ID
    int burst;      // 소요 시간 (CPU Burst)
    int arrival;    // 도착 시간 (단순 구현에서는 0으로 가정 가능)
    int remaining;  // RR 등에서 사용할 잔여 시간
} Process;

// FCFS 스케줄링 알고리즘 구현
// First-Come, First-Served
void fcfs(Process p[], int n) {
    int time = 0;   // 현재 시간

    printf("[FCFS Scheduling]\n");

    // 프로세스들을 도착 순서대로 처리
    for (int i = 0; i < n; i++) {
        printf("P%d 실행 (시작=%d, 종료=%d)\n",
               p[i].pid, time, time + p[i].burst);

        time += p[i].burst; // 현재 시간 갱신
    }

    printf("\n");
}

// SJF 스케줄링 알고리즘 구현
// Shortest Job First
void sjf(Process p[], int n) {
    int time = 0;   // 현재 시간

    // burst 기준으로 정렬
    for (int i = 0; i < n - 1; i++) {   // 선택 정렬, 
        for (int j = i + 1; j < n; j++) { // i번째 이후 원소들과 비교
            if (p[i].burst > p[j].burst) {
                Process temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    printf("[SJF Scheduling]\n");

    for (int i = 0; i < n; i++) {
        printf("P%d 실행 (시작=%d, 종료=%d)\n",
               p[i].pid, time, time + p[i].burst);
        time += p[i].burst;
    }

    printf("\n");
}

void rr(
    Process p[], 
    int n, // 프로세스 개수
    int quantum // 한 프로세스가 한 번에 사용할 수 있는 CPU 시간의 최대치
) {
    int time = 0;
    int done;

    // 잔여시간 초기화
    for (int i = 0; i < n; i++) {
        p[i].remaining = p[i].burst;
    }

    printf("[Round Robin Scheduling] quantum=%d\n", quantum); // 타임 퀀텀 출력

    while (1) {
        done = 1;

        for (int i = 0; i < n; i++) {
            if (p[i].remaining > 0) {
                done = 0;

                int exec = (p[i].remaining > quantum) ? quantum : p[i].remaining;

                printf("P%d 실행 (시작=%d, 실행=%d)\n",
                       p[i].pid, time, exec);

                time += exec;
                p[i].remaining -= exec;
            }
        }

        if (done) break;
    }

    printf("\n");
}

int main() {
    Process p[] = {
        {1, 5, 0, 0}, // 프로세스 ID, 실행 시간, 도착 시간, 잔여 시간
        {2, 2, 0, 0},
        {3, 8, 0, 0}
    };
    int n = sizeof(p) / sizeof(p[0]); // 프로세스 개수

    fcfs(p, n);

    // SJF 실행 위해 p 배열 초기화 다시 해야 함
    Process p2[] = {
        {1, 5, 0, 0},
        {2, 2, 0, 0},
        {3, 8, 0, 0}
    };
    sjf(p2, n);

    Process p3[] = {
        {1, 5, 0, 0},
        {2, 2, 0, 0},
        {3, 8, 0, 0}
    };
    rr(p3, n, 2);

    return 0;
} 