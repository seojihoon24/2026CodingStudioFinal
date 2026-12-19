/*
학번:22400354
이름:서지훈
아너코드 선언: 나 서지훈은 하나님과 사람 앞에서 정직하고 성실하게 코딩 테스트를 수행하겠습니다.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ORDERS 100  // 최대 주문정보 개수
#define STATUS_COUNT 3  // 주문 처리 상태 수
#define MENU_COUNT 3    // 주문 가능한 메뉴 개수

char* status_names[STATUS_COUNT] = {
    "Waiting",
    "Cooking",
    "Completed"
};

char* menu_names[MENU_COUNT] = {
    "Steak",
    "Pasta",
    "Pizza"
};

int menu_prices[MENU_COUNT] = {
    30000,
    18000,
    22000
};

typedef struct {
    char customer[50];        // 주문자 이름
    char memo[200];           // 요청사항 메모
    int steak;                // 스테이크 수량 (30,000원)
    int pasta;                // 파스타 수량 (18,000원)
    int pizza;                // 피자 수량 (22,000원)
    int total;                // 총 결제 금액
    int status;               // 0: Waiting, 1: Cooking, 2: Completed
    int remain_time;          // 남은 조리 시간 (분: 0, 10, 20, 30)
    char completed_time[20];  // 조리 완료 시각 (미완료 시 "-", 완료 시 "HH:MM")
} ORDER;

// 프로그램 핵심 전역 변수 3개
ORDER* list[MAX_ORDERS];        // 주문 정보 포인터 배열
int count = 0;                  // 현재 주문내역 개수
int current_time = 650;         // 분단위 가상 시각, 10:50으로 초기화 (첫 메뉴 출력 시 +10분 되어 11:00 시작)

// 시간 및 주방 상태 유틸리티 함수 (완성코드 제공)
void setTime(int hour, int minute);
void addMinutes(int minutes);
void getFormattedTime(char* buf);
void printCurrentTime();
void updateKitchen();

// 일반 유틸리티 및 기본 CRUD 함수 (완성코드 제공)
void printMenu();
void removeNewline(char* str);
int calcTotalPrice(ORDER* p);
void printOneOrder(ORDER* p, int index);
void printOneOrderDetail(ORDER* p, int index);
void loadOrders();
void saveOrders();
void listOrders();
void addOrder();

// 직접 구현해야 하는 함수들 (TODO)
void searchOrder();
void editOrder();
void removeOrder();
void startCooking();
void printReport();
void printReceipt();

int main() {
    int menu;

    loadOrders();
    setTime(10, 50);

    while (1) {
        addMinutes(10);
        updateKitchen();
        printMenu();

        if (scanf("%d", &menu) != 1) break;
        getchar();

        if (menu == 1) {
            listOrders();
        }
        else if (menu == 2) {
            addOrder();
        }
        else if (menu == 3) {
            searchOrder();
        }
        else if (menu == 4) {
            editOrder();
        }
        else if (menu == 5) {
            removeOrder();
        }
        else if (menu == 6) {
            startCooking();
        }
        else if (menu == 7) {
            printReport();
        }
        else if (menu == 8) {
            printReceipt();
        }
        else if (menu == 0) {
            saveOrders();
            for (int i = 0; i < count; i++) {
                free(list[i]);
            }
            printf("Data saved. Bye!\n");
            break;
        }
        else {
            printf("Invalid menu.\n");
        }
    }
    return 0;
}

void setTime(int hour, int minute) {
    current_time = hour * 60 + minute;
}

void addMinutes(int minutes) {
    current_time = (current_time + minutes) % (24 * 60);
}

void getFormattedTime(char* buf) {
    sprintf(buf, "%02d:%02d", current_time / 60, current_time % 60);
}

void printCurrentTime() {
    char buf[10];
    getFormattedTime(buf);
    printf("%s", buf);
}

void updateKitchen() {
    for (int i = 0; i < count; i++) {
        if (list[i]->status == 1) { // Cooking 상태인 주문만 시간 차감
            list[i]->remain_time -= 10;
            if (list[i]->remain_time <= 0) {
                list[i]->remain_time = 0;
                list[i]->status = 2; // Completed 전환
                getFormattedTime(list[i]->completed_time);
            }
        }
    }
}

void printMenu() {
    int waiting = 0, cooking = 0, completed = 0;
    for (int i = 0; i < count; i++) {
        if (list[i]->status == 0) waiting++;
        else if (list[i]->status == 1) cooking++;
        else if (list[i]->status == 2) completed++;
    }

    printf("\n===== Kitchen Order Manager [");
    printCurrentTime();
    printf("] =====\n");
    printf("(Waiting: %d | Cooking: %d | Completed: %d)\n", waiting, cooking, completed);
    printf("1. List All Orders\n");
    printf("2. Add Order\n");
    printf("3. Search Customer\n");
    printf("4. Edit Order\n");
    printf("5. Cancel Order\n");
    printf("6. Start Cooking\n");
    printf("7. Kitchen Status Report\n");
    printf("8. Print Receipt\n");
    printf("0. Save and Exit\n");
    printf("Select menu: ");
}


void removeNewline(char* str) {
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') str[len - 1] = '\0';
}

int calcTotalPrice(ORDER* p) {
    return (p->steak * menu_prices[0]) + (p->pasta * menu_prices[1]) + (p->pizza * menu_prices[2]);
}

void printOneOrder(ORDER* p, int index) {
    printf("[%d] %s (S:%d, P:%d, Z:%d | %d Won) - ",
           index + 1, p->customer, p->steak, p->pasta, p->pizza, p->total);
    if (p->status == 0) {
        printf("[Waiting]\n");
    }
    else if (p->status == 1) {
        printf("[Cooking - %d min left]\n", p->remain_time);
    }
    else {
        printf("[Completed at %s]\n", p->completed_time);
    }
} 

void printOneOrderDetail(ORDER* p, int index) {
    printf("\n[%d] Customer: %s\n", index + 1, p->customer);
    printf("Menu      : Steak %d, Pasta %d, Pizza %d\n", p->steak, p->pasta, p->pizza);
    printf("Total     : %d Won\n", p->total);
    printf("Status    : %s", status_names[p->status]);
    if (p->status == 1) {
        printf(" (%d min left)", p->remain_time);
    }
    else if (p->status == 2) {
        printf(" (at %s)", p->completed_time);
    }
    printf("\n");
    printf("Memo      : %s\n", p->memo);
}

void loadOrders() {
    FILE* fp;
    ORDER* p;
    int result;

    fp = fopen("orders.txt", "r");
    count = 0;
    if (fp == NULL) {
        printf("orders.txt file not found. Start with empty list.\n");
        return;
    }

    while (count < MAX_ORDERS) {
        p = (ORDER*)malloc(sizeof(ORDER));
        if (p == NULL) {
            printf("Memory allocation failed.\n");
            break;
        }
        if (fgets(p->customer, sizeof(p->customer), fp) == NULL) {
            free(p);
            break;
        }
        removeNewline(p->customer);

        if (fgets(p->memo, sizeof(p->memo), fp) == NULL) {
            free(p);
            break;
        }
        removeNewline(p->memo);

        result = fscanf(fp, "%d %d %d",
                        &p->steak,
                        &p->pasta,
                        &p->pizza);
        if (result != 3) {
            free(p);
            break;
        }
        fgetc(fp); // consume newline
        p->total = calcTotalPrice(p);
        p->status = 0;
        p->remain_time = 0;
        strcpy(p->completed_time, "-");
        list[count] = p;
        count++;
    }
    fclose(fp);
}

void saveOrders() {
    FILE* fp;
    fp = fopen("orders.txt", "w");
    if (fp == NULL) {
        printf("File save error.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n", list[i]->customer);
        fprintf(fp, "%s\n", list[i]->memo);
        fprintf(fp, "%d %d %d\n",
                list[i]->steak,
                list[i]->pasta,
                list[i]->pizza);
    }
    fclose(fp);
}

void listOrders() {
    if (count == 0) {
        printf("No orders.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printOneOrder(list[i], i);
    }
}

void addOrder() {
    ORDER* p;

    if (count >= MAX_ORDERS) {
        printf("Order list is full.\n");
        return;
    }

    p = (ORDER*)malloc(sizeof(ORDER));
    if (p == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    printf("Customer Name: ");
    fgets(p->customer, sizeof(p->customer), stdin);
    removeNewline(p->customer);

    printf("Memo: ");
    fgets(p->memo, sizeof(p->memo), stdin);
    removeNewline(p->memo);

    printf("Steak count (30,000 Won): ");
    scanf("%d", &p->steak);

    printf("Pasta count (18,000 Won): ");
    scanf("%d", &p->pasta);

    printf("Pizza count (22,000 Won): ");
    scanf("%d", &p->pizza);
    getchar();

    p->total = calcTotalPrice(p);
    p->status = 0;          // Waiting
    p->remain_time = 0;
    strcpy(p->completed_time, "-");

    list[count] = p;
    count++;

    printf("Order added. (Total: %d Won)\n", p->total);
}

void searchOrder() {
    /*
        TODO:
        1. 전체 주문(list)의 customer에 keyword가 포함되어 있는지 strstr()로 확인한다.
        2. 일치하는 주문은 printOneOrderDetail()로 출력한다.
        3. 검색 결과가 없으면 안내 메시지("No matching order.")를 출력한다.
    */
    char keyword[50];
    int found = 0;

    printf("Enter customer keyword: ");
    fgets(keyword, sizeof(keyword), stdin);
    removeNewline(keyword);

    // TODO: Write your code here
    
    //1. 0번 주문부터 count-1 번의 주문까지 하니씩 반복
    for(int i =0;i < count;i++){
     // 2. i번째의 주문이름에 keyword가 들어있다면
        if(strstr(list[i]->customer, keyword) != NULL){
            //3. 그 주문을 상세 출력하고 찾은 개수 Found 1을 늘림
            printOneOrderDetail(list[i], i);
            found ++;
        }
    }    
    //4. 반복이 끝났는데 found가 0이면 "NO mathing order"를 출력
    if(found ==0) printf("NO mathing order.\n");
    //5. 하나 이상 찾았으면 몇건 찾았는지 출력
    else printf("\n%d order(s) found.\n", found);
    

}

void editOrder() {
    /*
        TODO:
        1. 선택한 주문이 Waiting(0) 상태가 아니면 수정 불가 메시지를 출력하고 종료한다.
        2. 주문자 이름, 요청사항 메모, 스테이크/파스타/피자 수량을 새로 입력받는다.
        3. calcTotalPrice(p)를 호출하여 총 결제 금액(p->total)을 다시 계산한다.
    */
    ORDER* p;
    int no;
    if (count == 0) {
        printf("No orders to edit.\n");
        return;
    }
    printf("\nEnter order number to edit: ");
    scanf("%d", &no);
    getchar();
    if (no < 1 || no > count) {
        printf("Invalid number.\n");
        return;
    }
    p = list[no - 1];
    printOneOrderDetail(p, no - 1);

    // TODO: Write your code here
    
    //1. 상태가 Watting(0) 이 아니라면 " 이미 ~ 상태라 수정이 불가" 를 출력 후 함수종료
    if(p->status != 0){
        printf("이미 %s 상태라 수정이 불가.\n", status_names[p->status]);
        return;
    }
    //2. 새 이름을 fgets로 입력바고, 끝의 엔터를 지움
    printf("\n New Customer Name: ");
    fgets(p->customer, sizeof(p->customer),stdin);
    removeNewline(p->customer);
    //3. 새 메모를 fgets로 입력받고 , 끝의 엔터를 지움
    printf("\n New Memo: ");
    fgets(p->memo, sizeof(p->memo),stdin);
    removeNewline(p->memo);
    //4. 스테이크, 파스타, 피자 수량을 scanf로 입력
    printf("New Steak count 30,000 Won: ");
    scanf("%d", &p->steak);
    printf("New Pasta count 18,000 Won: ");
    scanf("%d", &p->pasta);
    printf("New Pizza count 22,000 Won: ");
    scanf("%d", &p->pizza);
    //5. 남아있는 엔터 지움(getchar)
    getchar();
    //6. calcTotalPrice로 총액 계산, total에 저장 결과 출력
    printf("Order edited. Total: %d Won\n", p->total);

}

void removeOrder() {
    /*
        TODO:
        1. 선택한 주문이 Waiting(0) 상태가 아니면 취소 불가 메시지를 출력하고 종료한다.
        2. 선택한 주문의 메모리를 free()로 해제한다.
        3. 뒤쪽 포인터 배열 요소를 한 칸씩 앞으로 이동한다.
        4. 전역 변수 count를 1 감소시킨다.
    */
    int no;
    if (count == 0) {
        printf("No orders to cancel.\n");
        return;
    }
    printf("\nEnter order number to cancel: ");
    scanf("%d", &no);
    getchar();
    if (no < 1 || no > count) {
        printf("Invalid number.\n");
        return;
    }
    printOneOrderDetail(list[no - 1], no - 1);

    // TODO: Write your code here
    
    //1. 주문상태가  Waiting(0)이 아ㅣ면 " 이미 ~ 상타라 취고 불가", 출력 후 함수종료
    if(list[no-1]->status != 0) {
        printf("이미 %s 상태라서 취소 불가", status_names[list[no-1]->status]);
    }
    //2. 취소할 주문의 메모리를 free로 해제
    free(list[no-1]);
    //3. 취소한 자리부터 끝까지 뒤칸의 포인터를 한칸씩 앞으로 당김
    for(int i=no-1;i<count;i++){
        list[i] = list[i+1];
    }
    //4. 주문 개수 count --1, 취고 완료 메세지 출력
    count --;
    printf("Order canceled.\n");

}

void startCooking() {
    /*
        TODO:
        1. 선택한 주문이 Waiting(0) 상태인지 확인한다. (이미 Cooking 또는 Completed 상태면 안내 메시지 출력 후 종료)
        2. 상태를 Cooking(1)으로 변경하고, 남은 조리 시간(remain_time)을 30으로 설정한다.
        3. 조리 시작 안내 메시지를 출력한다.
    */
    ORDER* p;
    int no;
    if (count == 0) {
        printf("No orders to cook.\n");
        return;
    }
    printf("\nEnter order number to start cooking: ");
    scanf("%d", &no);
    getchar();
    if (no < 1 || no > count) {
        printf("Invalid number.\n");
        return;
    }
    p = list[no - 1];
    printOneOrderDetail(p, no - 1);

    // TODO: Write your code here
    
    //1. 주문 상태가  Waiting(0)이 아니라면 "이미 ~ 상태라 시작 불가" 출력 후 함수종료
    if(p->status != 0){
        printf("이미 %s 상태라 시작 불가", status_names[p->status]);
        return;
    }
    //2. 상태를 Cooking(1)로 바꿈
    p->status = 1;
    //3. 남은 조리시간을 30분으로 설정
    p->remain_time = 30;
    //4. 누구의 조리를 시작했는지 출력
    printf("Start cooking for %s.\n", p->customer);
    

}

void printReport() {
 
    int status_count[STATUS_COUNT] = {0};
    int total_menu[MENU_COUNT] = {0};
    int selected[MAX_ORDERS] = {0};
    int completed_sales = 0;
    int pending_sales = 0;

    if (count == 0) {
        printf("No orders for report.\n");
        return;
    }

    printf("\n===== Kitchen Sales & Status Report =====\n");
    // TODO 1: 상태별 건수, 확정 매출, 미완료 예상 매출 출력
    
    //1-1. 전제 주문을 반복하면서 그 주문상태 번호칸의 status_count를 1늘림
    for(int i=0;i<count;i++){
        status_count[list[i]->status]++;
        //1-2, Completed면 확정 매출, 아니면 미완료 예상 매출액 total을 더함
        if(list[i]->status ==2) completed_sales += list[i]->total;
        else pending_sales += list[i]->total;
    }    
    //1-3. 전체 주문건수를 출력
    printf("Total Order: %d.\n", count);
    //1-4. status_names을 반복, 상태별 건수 출력
    for(int i =0;i<STATUS_COUNT ;i++){
        printf("%-10s : %d\n", status_names[i], status_count[i]);
    }
    //1-5. 확적 매출과 미완료 예상 매출을 출력
   printf("Completed Sales : %d Won.\n", completed_sales);
   printf("Pending Sales : %d Won.\n", pending_sales);
    // TODO 2: 메뉴별 전체 판매 수량 출력
    
    //2-1. 전체 주문을 반복, 스테이크, 파스타, 피자수량을 total_menu 0, 1, 2칸에 저장
    for(int i=0;i<count;i++){
        total_menu[0] += list[i]->steak;
        total_menu[1] += list[i]->pasta;
        total_menu[2] += list[i]->pizza;
    }
    //2-2. menu_names와 함꼐 메뉴별 수량을 출력
    for(int i=0;i<MENU_COUNT;i++){
        printf("%-6s : %d.\n", menu_names[i], total_menu[i]);
    }
 

    printf("\n===== Completed Orders =====\n");
    // TODO 3-1: 완료된 주문(status == 2) 목록 출력 (printOneOrder 활용)
    
    //3-1-1. 완료된 주문이 하나도 없으면 None을 출력
    if(status_count[2] == 0) printf("None.\n");
    //3-1-2. 전체를 반복하면서 Completed(2)인 주문만 printOneOrder로 출력
    for(int i=0;i<count;i++){
        if(list[i]->status == 2) printOneOrder(list[i], i);
    }

    printf("\n===== Pending Orders (Waiting / Cooking) =====\n");
    // TODO 3-2: 미완료 주문(status != 2) 목록 출력 (printOneOrder 활용)
    
    //3-2-1. Waiting과 Cooking이 하나도 없다면, None를 출력
    if(status_count[0] + status_count[1] == 0) printf("None.\n");
    //3-2-2. 전체를 반복하면서 Completed가 아닌 주문만 printOneOrder로 출력
    for(int i=0;i<count;i++){
        if(list[i]->status != 2) printOneOrder(list[i], i);
    }

    printf("\n===== Top 3 Orders by Amount =====\n");
    // TODO 4: 결제 금액 기준 Top 3 주문 출력
    
    //4-1. 1등부터 3등까지 반복
    for(int rank =1;rank <=3 && rank <= count ;rank++){
        //4-2. 이번 등수의 최대값 max_idx를 -1로 둠(아직 없음)    
        int max_idx = -1;
        //4-3. 전체 주문을 반복하면서 이미 뽑힌(selected가 1)인 주문을 제외
        for(int i =0;i<count;i++){
            if(selected[i] == 1) continue;
        //4-4, 아직 후보가 없거나 지금 주문 total이 더크면 max_idx를 지금 위치로 변경
        if(max_idx == -1 || list[i]->total>list[max_idx]->total) max_idx = i;
        }
    
    //4-5. 찾은 주문을 selected에 1로 표시, 다음 등수에서 빠지게
    selected[max_idx] = 1;
    //4-6. 등수와 함께 그 주문을 printOneorder로 출력.
    printf("Top: %d.\n", rank);
    printOneOrder(list[max_idx], max_idx);
}
}

//추가: 영수증 출력 기능

void printReceipt() {
    ORDER* p;
    int no;

    // 1. 주문이 하나도 없으면 안내 후 종료한다
    if (count == 0) {
        printf("No order.\n");
        return;
    }
    // 2. 영수증을 볼 주문 번호를 입력받고 엔터를 지운다
    printf("Enter order number for receipt: ");
    scanf("%d", &no);
    getchar();
    // 3. 번호가 범위를 벗어나면 안내 후 종료한다
    if(no <1 || no >count){
        printf("Invalid number.\n");
        return;
    }
    // 4. 선택한 주문을 p에 담고 영수증 제목과 주문자 이름을 출력한다
    p = list[no-1];
    printf("\n====== Receipt ======\n");
    printf("Customer : %s\n", p->customer);
    // 5. 스테이크를 1개 이상 시켰으면 개수와 금액을 출력한다
    if(p->steak >= 1) printf("Steak x %d : %d Won.\n", p->steak, p->steak * 30000);
    // 6. 파스타를 1개 이상 시켰으면 개수와 금액을 출력한다
    if(p->pasta >= 1) printf("Pasta x %d : %d Won.\n", p->pasta, p->pasta * 18000);
    // 7. 피자를 1개 이상 시켰으면 개수와 금액을 출력한다
    if(p->pizza >= 1) printf("Pizza x %d : %d Won.\n", p->pizza, p->pizza * 22000);
    // 8. 총액을 출력한다
    printf("Total : %d Won.\n", p->total);
    printf("=======================\n");
}
