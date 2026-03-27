#include <windows.h>
#pragma execution-character-set("gbk")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PARKING_SIZE 3  // 停车场最多容纳3辆车

// 车辆信息
typedef struct Car {
    char license[10];    // 车牌号（简单字符串）
    struct Car *next;    // 用于队列的指针
} Car;

// ---------- 栈（停车场）----------
typedef struct {
    Car *data[PARKING_SIZE];  // 栈数组，存放Car指针
    int top;                  // 栈顶指针（-1表示空）
} ParkingStack;

// ---------- 队列（便道）----------
typedef struct {
    Car *front;   // 队头指针
    Car *rear;    // 队尾指针
    int count;    // 元素个数（可选，方便判空）
} WaitQueue;

// 全局变量
ParkingStack parking;
WaitQueue waiting;

// ========== 函数声明 ==========
// 栈操作
void initParking(ParkingStack *s);
int isParkingFull(ParkingStack *s);
int isParkingEmpty(ParkingStack *s);
void pushParking(ParkingStack *s, Car *car);
Car* popParking(ParkingStack *s);
Car* topParking(ParkingStack *s);

// 队列操作
void initWaiting(WaitQueue *q);
int isWaitingEmpty(WaitQueue *q);
void enqueueWaiting(WaitQueue *q, Car *car);
Car* dequeueWaiting(WaitQueue *q);

// 辅助函数
int isCarInParking(ParkingStack *s, char *license);
int isCarInWaiting(WaitQueue *q, char *license);
int findCarInParking(ParkingStack *s, char *license);

// 核心功能
void arrive(char *license);
void leave(char *license);
void showParking();
void showWaiting();
void freeAll();

// ========== 栈操作实现 ==========
void initParking(ParkingStack *s) {
    s->top = -1;  // 初始化栈，将top设置为-1
}

int isParkingFull(ParkingStack *s) {
    // 判断栈是否已满，已满返回1，否则返回0
    return (s->top == PARKING_SIZE - 1) ? 1 : 0;
}

int isParkingEmpty(ParkingStack *s) {
    // 判断栈是否为空，为空返回1，否则返回0
    return (s->top == -1) ? 1 : 0;
}

void pushParking(ParkingStack *s, Car *car) {
    // 将车辆压入栈（停车场）
    if (isParkingFull(s)) {
        printf("停车场已满，无法停车！\n");
        return;
    }
    s->data[++s->top] = car;
}

Car* popParking(ParkingStack *s) {
    // 弹出栈顶车辆并返回
    if (isParkingEmpty(s)) {
        return NULL;
    }
    return s->data[s->top--];
}

Car* topParking(ParkingStack *s) {
    // 返回栈顶车辆（不弹出）
    if (isParkingEmpty(s)) {
        return NULL;
    }
    return s->data[s->top];
}

// ========== 队列操作实现 ==========
void initWaiting(WaitQueue *q) {
    // 初始化队列，front和rear置为NULL，count置为0
    q->front = q->rear = NULL;
    q->count = 0;
}

int isWaitingEmpty(WaitQueue *q) {
    // 判断队列是否为空，为空返回1，否则返回0
    return (q->count == 0) ? 1 : 0;
}

void enqueueWaiting(WaitQueue *q, Car *car) {
    // 将车辆入队（便道等待）
    car->next = NULL;  // 将car->next设置为NULL
    if (isWaitingEmpty(q)) {
        // 空队列
        q->front = q->rear = car;
    } else {
        // 非空队列
        q->rear->next = car;
        q->rear = car;
    }
    q->count++;  // 更新count
}

Car* dequeueWaiting(WaitQueue *q) {
    // 将队首车辆出队并返回
    if (isWaitingEmpty(q)) {
        return NULL;
    }
    Car *temp = q->front;
    q->front = q->front->next;  // 更新front指针
    q->count--;
    if (q->front == NULL) {
        // 如果队列变空，rear也要置为NULL
        q->rear = NULL;
    }
    return temp;
}

// ========== 辅助函数实现 ==========
int isCarInParking(ParkingStack *s, char *license) {
    // 遍历停车场栈，检查车牌是否存在
    for (int i = 0; i <= s->top; i++) {
        if (strcmp(s->data[i]->license, license) == 0) {
            return 1;  // 存在返回1
        }
    }
    return 0;  // 否则返回0
}

int isCarInWaiting(WaitQueue *q, char *license) {
    // 遍历便道队列，检查车牌是否存在
    Car *p = q->front;
    while (p != NULL) {
        if (strcmp(p->license, license) == 0) {
            return 1;  // 存在返回1
        }
        p = p->next;
    }
    return 0;  // 否则返回0
}

int findCarInParking(ParkingStack *s, char *license) {
    // 在停车场栈中查找车辆，返回下标
    for (int i = 0; i <= s->top; i++) {
        if (strcmp(s->data[i]->license, license) == 0) {
            return i;  // 找到返回下标
        }
    }
    return -1;  // 未找到返回-1
}

// ========== 核心功能实现 ==========
void arrive(char *license) {
    // 实现车辆到达逻辑
    // 1. 检查车辆是否已在停车场或便道
    if (isCarInParking(&parking, license) || isCarInWaiting(&waiting, license)) {
        printf("车辆已在系统中！\n");
        return;
    }

    // 2. 创建新车辆节点
    Car *newCar = (Car*)malloc(sizeof(Car));
    strcpy(newCar->license, license);
    newCar->next = NULL;

    // 3. 如果停车场未满
    if (!isParkingFull(&parking)) {
        pushParking(&parking, newCar);
        printf("车辆 %s 已停入停车场（车位%d）\n", license, parking.top + 1);
    } else {
        // 4. 否则，加入便道
        enqueueWaiting(&waiting, newCar);
        printf("停车场已满，车辆 %s 进入便道等待\n", license);
    }
}

void leave(char *license) {
    // 实现车辆离开逻辑
    // 步骤1：在停车场中查找车辆位置
    int pos = findCarInParking(&parking, license);
    if (pos == -1) {
        printf("未找到车辆 %s！\n", license);
        return;
    }

    // 步骤2：暂存目标车辆上方的车辆
    Car *tempStack[PARKING_SIZE];
    int tempCount = 0;
    while (parking.top > pos) {
        tempStack[tempCount++] = popParking(&parking);
    }

    // 步骤3：弹出目标车辆
    Car *target = popParking(&parking);
    printf("车辆 %s 离开\n", target->license);
    free(target);  // 释放内存

    // 步骤4：将暂存车辆重新入栈（注意顺序：后出栈的先入栈）
    for (int i = tempCount - 1; i >= 0; i--) {
        pushParking(&parking, tempStack[i]);
    }
    printf("其后车辆重新停入\n");

    // 步骤5：如果便道非空，将队首车辆移入停车场
    if (!isWaitingEmpty(&waiting)) {
        Car *waitCar = dequeueWaiting(&waiting);
        pushParking(&parking, waitCar);
        printf("便道车辆 %s 进入停车场\n", waitCar->license);
    }
}

void showParking() {
    // 显示停车场状态
    printf("\n===== 停车场状态 =====\n");
    if (isParkingEmpty(&parking)) {
        printf("停车场为空\n");
        return;
    }
    // 按从入口到出口的顺序显示（即从栈底到栈顶）
    for (int i = 0; i <= parking.top; i++) {
        printf("车位 %d: %s\n", i + 1, parking.data[i]->license);
    }
}

void showWaiting() {
    // 显示便道状态
    printf("\n===== 便道状态 =====\n");
    if (isWaitingEmpty(&waiting)) {
        printf("便道无等待车辆\n");
        return;
    }
    // 按排队顺序显示（从队头到队尾）
    printf("便道等待车辆：");
    Car *p = waiting.front;
    while (p != NULL) {
        printf("%s ", p->license);
        p = p->next;
    }
    printf("\n");
}

void freeAll() {
    // 释放所有动态分配的内存
    // 1. 释放停车场中的所有车辆节点
    while (!isParkingEmpty(&parking)) {
        Car *car = popParking(&parking);
        free(car);
    }
    // 2. 释放便道中的所有车辆节点
    while (!isWaitingEmpty(&waiting)) {
        Car *car = dequeueWaiting(&waiting);
        free(car);
    }
}

// ========== 主函数 ==========
int main() {
    // 初始化栈和队列
    initParking(&parking);
    initWaiting(&waiting);

    int choice;
    char license[10];

    while (1) {
        printf("\n===== Parking System =====\n");
        printf("1. Car Arrive\n");
        printf("2. Car Leave\n");
        printf("3. Check Parking Lot\n");
        printf("4. Check Waiting Queue\n");
        printf("0. Exit\n");
        printf("Please choose:");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("请输入车牌号：");
                scanf("%s", license);
                arrive(license);
                break;
            case 2:
                printf("请输入车牌号：");
                scanf("%s", license);
                leave(license);
                break;
            case 3:
                showParking();
                break;
            case 4:
                showWaiting();
                break;
            case 0:
                freeAll();
                printf("系统退出，再见！\n");
                return 0;
            default:
                printf("无效选择！请重新输入。\n");
        }
    }
    return 0;
}