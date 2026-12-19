# 최종 테스트: 주방 예약 주문·매출 관리 프로그램

## 코드 작성시 주의 사항

소스 코드 맨 위에 학번과 이름을 적고, 아너코드 선언문을 직접 입력할 것!
> 나 서지훈은 하나님과 사람 앞에서 정직하고 성실하게 코딩 테스트를 수행하겠습니다.

---

## 1. 문제 개요

레스토랑 주방에서 하루 동안 접수된 예약 주문서를 관리하는 프로그램을 작성하시오.

프로그램은 `orders.txt` 파일에서 주문 정보를 읽어오며/ **메인 메뉴가 한 번 표시될 때마다 가상의 시계가 10분씩 흐른다.** /(시작은 11:00)  
사용자는 메뉴를 통해 주문 내역을 조회, 추가, 검색, 수정, 취소하고, 대기 중인 주문을 선택하여 조리를 시작(`Start Cooking`)할 수 있다. 조리가 시작된 각 주문에 대해 조리시간 30분이 소요되며, 30분이 경과하면 자동으로 조리 완료(`Completed`) 처리되고 완료 시각이 기록된다.

---

## 2. 메뉴 구성
프로그램 시작 시점 기준
```text
===== Kitchen Order Manager [11:00] =====
(Waiting: 20 | Cooking: 0 | Completed: 0)
1. List All Orders
2. Add Order
3. Search Customer
4. Edit Order
5. Cancel Order
6. Start Cooking
7. Kitchen Status Report
0. Save and Exit
Select menu:
```

---

## 3. 데이터 구조 및 전역 변수

```c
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
    char customer[50];        // 주문자 이름 (빈칸없음)
    char memo[200];           // 요청사항 메모 (빈칸 포함, 1줄)
    int steak;                // 스테이크 주문 수량 (가격: 30,000원)
    int pasta;                // 파스타 주문 수량 (가격: 18,000원)
    int pizza;                // 피자 주문 수량 (가격: 22,000원)
    int total;                // 총 결제 금액
    int status;               // 주문 처리상태, 0: Waiting, 1: Cooking, 2: Completed
    int remain_time;          // 남은 조리 시간 (분: 0, 10, 20, 30)
    char completed_time[20];  // 조리 완료 시각 (미완료 시 "-", 완료 시 "HH:MM")
} ORDER;

// 프로그램 핵심 전역 변수 3개
ORDER* list[MAX_ORDERS];        // 주문 정보 포인터 배열
int count = 0;                  // 현재 주문내역 개수
int current_time = 650;         // 분단위 가상 시각, 10:50으로 초기화 (첫 메뉴 출력 시 +10분 되어 11:00 시작)
```

---

## 4. 주문 상태 번호 (`status`)

| 번호 | 상태 | 설명 |
|---:|---|---|
| 0 | `Waiting` | 주문 접수 후 조리 대기 중 (수정/취소 가능) |
| 1 | `Cooking` | 주방에서 조리 중 (메뉴 표시마다 10분씩 차감) |
| 2 | `Completed` | 조리 완료 (`completed_time`에 완료 시각 기록) |

---

## 5. 파일 형식 (`orders.txt`)

주문 하나는 3줄로 저장된다. (파일 로드 시 상태는 `Waiting(0)`, 남은 시간은 `0`, 완료 시각은 `"-"`로 자동 초기화된다.)

```text
주문자 이름
요청사항 메모
스테이크수 파스타수 피자수
```

예시:

```text
김민수
창가 자리 부탁드립니다. 스테이크는 미디엄 레어로 해주세요.
2 1 0
```

---

## 6. 함수별 정리

| 함수 | 파라미터 | 리턴값 | 수행 내용 개요 | 코드 |
|---|---|---|---|---|
| `setTime` | `int hour, int minute` | 없음 | 전역 `current_time`을 설정한다. | 제공 |
| `addMinutes` | `int minutes` | 없음 | 전역 `current_time`을 `minutes`만큼 증가시킨다. | 제공 |
| `getFormattedTime` | `char* buf` | 없음 | 현재 가상 시각을 `"HH:MM"` 문자열로 `buf`에 저장한다. | 제공 |
| `printCurrentTime` | 없음 | 없음 | 현재 가상 시각을 `"HH:MM"` 형식으로 출력한다. | 제공 |
| `updateKitchen` | 없음 | 없음 | `Cooking` 상태 주문의 `remain_time`을 10분 차감하고, 0분이 되면 `Completed`로 변경 후 완료 시각을 기록한다. | 제공 |
| `printMenu` | 없음 | 없음 | 현재 시각 및 상태 요약이 포함된 메인 메뉴를 출력한다. | 제공 |
| `removeNewline` | `char* str` | 없음 | 문자열 끝의 개행 문자를 제거한다. | 제공 |
| `calcTotalPrice` | `ORDER* p` | `int` | 메뉴 수량 기반 총 결제 금액을 계산하여 반환한다. | 제공 |
| `printOneOrder` | `ORDER* p, int index` | 없음 | 주문 1건의 요약 정보를 출력한다. | 제공 |
| `printOneOrderDetail` | `ORDER* p, int index` | 없음 | 주문 1건의 상세 정보를 출력한다. | 제공 |
| `loadOrders` | 없음 | 없음 | `orders.txt`에서 데이터를 읽고 동적 할당하여 `list`에 저장한다. | 제공 |
| `saveOrders` | 없음 | 없음 | 현재 `list`의 주문 목록을 `orders.txt`에 저장한다. | 제공 |
| `listOrders` | 없음 | 없음 | 전체 주문 목록을 출력한다. | 제공 |
| `addOrder` | 없음 | 없음 | 새 주문을 입력받아 동적 할당 후 `list`에 추가한다. | 제공 |
| `searchOrder` | 없음 | 없음 | 주문자 이름 키워드로 주문을 검색한다. | **직접 구현** |
| `editOrder` | 없음 | 없음 | `Waiting` 상태인 주문 정보를 수정한다. | **직접 구현** |
| `removeOrder` | 없음 | 없음 | `Waiting` 상태인 주문을 취소하고 배열을 앞으로 이동한다. | **직접 구현** |
| `startCooking` | 없음 | 없음 | `Waiting` 상태인 주문을 선택해 조리를 시작(`Cooking`, 30분)한다. | **직접 구현** |
| `printReport` | 없음 | 없음 | 상태별 현황, 확정/예상 매출, 메뉴별 판매량, 완료/미완료 목록, Top 3 주문을 출력한다. | **직접 구현** |

---

## 7. 구현 기능 안내

### 1. List All Orders (완성코드 제공)
저장된 모든 주문 정보와 현재 상태(`Waiting`, `Cooking - X min left`, `Completed at HH:MM`)를 출력한다.

### 2. Add Order (완성코드 제공)
새로운 예약 주문을 `Waiting` 상태로 추가한다.

### 3. Search Customer (코드 직접 완성)
주문자 이름에 포함된 키워드(`strstr`)로 주문을 검색하고 일치하는 주문의 상세 정보를 출력한다.

### 4. Edit Order (코드 직접 완성)
선택한 주문의 정보를 수정한다. 단, `Waiting(0)` 상태가 아닌 주문(이미 조리 중이거나 완료된 주문)은 수정할 수 없도록 안내 메시지를 출력한다.

### 5. Cancel Order (코드 직접 완성)
선택한 주문을 취소한다. `Waiting(0)` 상태인 경우에만 `free()`로 메모리를 해제하고 뒤쪽 포인터 배열 요소를 한 칸씩 앞으로 이동한 뒤 `count`를 1 감소시킨다.

```c
free(list[no - 1]);

for (int i = no - 1; i < count - 1; i++) {
    list[i] = list[i + 1];
}
count--;
```

### 6. Start Cooking (코드 직접 완성)
`Waiting(0)` 상태인 주문을 선택하여 `Cooking(1)` 상태로 변경하고, 남은 조리 시간(`remain_time`)을 `30`으로 설정한다.

### 7. Kitchen Status Report (코드 직접 완성)
다음 정보를 출력한다.
- 전체 주문 건수 및 상태별 건수 (`Waiting`, `Cooking`, `Completed`)
- 확정 매출액 (`Completed` 주문 금액 합계) 및 미완료 예상 매출액 (`Waiting` + `Cooking` 주문 금액 합계)
- 메뉴별(`Steak`, `Pasta`, `Pizza`) 총 주문 수량
- 완료된 주문 목록(`Completed`)과 미완료 주문 목록(`Waiting` / `Cooking`) 구분 출력
- 결제 금액 기준 Top 3 주문

### 8. My menu (코드 직접 완성)
자신이 직접 설계하고 구현한 기능을 메뉴에 추가하여 수행한다.

### 0. Save and Exit (완성코드 제공)
현재 데이터를 `orders.txt`에 저장하고 동적 할당된 메모리를 해제한 뒤 프로그램을 종료한다.

---

## 8. Github 제출 파일 체크

- 최종 완성된 `main.c` 소스 코드
- 변경된 `orders.txt`
- 실행 결과 화면 캡처 이미지 (`screenshots` 폴더에 저장)
- `README.md` 파일에 자신이 구현한 메뉴별 설명과 화면 캡처 이미지에 대한 설명 추가

## 9. 필수 사항

- 반드시 LMS Final Test에 구현 영상 및 소감 등을 제출해야 함 
- 구현 영상은 자신의 Youtube에 업로드 후, URL을 제출하며, 채점시 정상적으로 재생되지 않는 경우 불인정

---

## 10. 구현 내용 (22400354 서지훈)

### 메뉴별 설명

| 메뉴 | 함수 | 구현 내용 |
|---|---|---|
| 1. List All Orders | `listOrders` | (제공 코드) 전체 주문을 `[번호] 이름 (S, P, Z 수량 \| 금액) - [상태]` 한 줄씩 출력한다. |
| 2. Add Order | `addOrder` | (제공 코드) 이름, 메모, 메뉴별 수량을 입력받아 `Waiting` 상태로 추가하고 총액을 출력한다. |
| 3. Search Customer | `searchOrder` | 전체 주문을 돌며 `strstr()`로 이름에 키워드가 들어 있는지 확인한다. 일치하는 주문은 `printOneOrderDetail()`로 상세 출력하고 찾은 개수를 센다. 하나도 없으면 안내 메시지를, 있으면 `N order(s) found.`를 출력한다. |
| 4. Edit Order | `editOrder` | 선택한 주문이 `Waiting`이 아니면 "이미 ~ 상태라 수정이 불가"를 출력하고 끝낸다. `Waiting`이면 이름, 메모(`fgets`)와 스테이크·파스타·피자 수량(`scanf`)을 새로 입력받는다. |
| 5. Cancel Order | `removeOrder` | 선택한 주문의 메모리를 `free()`로 해제하고, 그 뒤의 포인터를 한 칸씩 앞으로 당긴 뒤 `count`를 1 줄인다. `Waiting`이 아닌 주문이면 "이미 ~ 상태라서 취소 불가"를 출력한다. |
| 6. Start Cooking | `startCooking` | 선택한 주문이 `Waiting`이 아니면 "이미 ~ 상태라 시작 불가"를 출력하고 끝낸다. `Waiting`이면 상태를 `Cooking(1)`, 남은 조리 시간을 30분으로 바꾸고 `Start cooking for 이름.`을 출력한다. |
| 7. Kitchen Status Report | `printReport` | ① 전체 주문 수와 상태별 건수, 확정 매출(`Completed` 합계)과 미완료 예상 매출(`Waiting`+`Cooking` 합계) ② 메뉴별 총 수량 ③ 완료 주문 목록과 미완료 주문 목록(없으면 `None.`) ④ 결제 금액 기준 Top 3를 출력한다. Top 3는 1등부터 3등까지 반복하며, 아직 뽑히지 않은 주문 중 금액이 가장 큰 주문을 골라 `selected`에 표시하는 방식이다. |
| 8. Print Receipt | `printReceipt` | **직접 설계한 메뉴.** 주문 번호를 입력받아 영수증을 출력한다. 수량이 1개 이상인 메뉴만 `메뉴 x 수량 : 금액`으로 보여 주고 마지막에 총액을 출력한다. 주문이 없거나 번호가 범위를 벗어나면 안내 메시지를 출력한다. |
| 0. Save and Exit | `saveOrders` | (제공 코드) `orders.txt`에 저장하고 메모리를 해제한 뒤 종료한다. |

### 실행 화면 캡처

캡처는 모두 `screenshots/` 폴더에 있다. 1·2·3·5·6번은 한 번의 실행에서 순서대로 찍은 것이다. 7번과 4번은 영상 촬영 이후 수정한 코드로 다른 실행에서 찍었고, 8번은 또 다른 실행에서 찍었다.

#### 1. List All Orders — `[11:30]`
![List All Orders](screenshots/1_list_orders.png)

`orders.txt`에서 읽은 주문 20건이 모두 `Waiting` 상태로 출력된다. 화면 위 상태 요약도 `Waiting: 20`이다.

#### 2. Add Order — `[11:50]`
![Add Order](screenshots/2_add_order.png)

이름 `김민수`, 메모 `없습니다`, 스테이크 1·파스타 1·피자 2개로 주문을 추가했다. 총액은 30,000 + 18,000 + 22,000×2 = 92,000원으로 계산되어 출력된다.

#### 3. Search Customer — `[12:00]`
![Search Customer](screenshots/3_search_customer.png)

키워드 `수`로 검색하니 이름에 `수`가 들어간 주문 4건([1] 김민수, [14] 수지, [21] 김민수, [22] 김민수)이 상세 정보와 함께 나오고, 마지막에 `4 order(s) found.`가 출력된다.

#### 4. Edit Order — `[11:30]` (7번과 같은 실행)
![Edit Order](screenshots/4_edit_order.png)

10번 주문(손예진, `Waiting`, 88,000원)의 상세 정보를 보여 준 뒤, 이름을 `서지훈`, 메모를 `배고픕니다`, 수량을 스테이크 1·파스타 1·피자 1개로 바꾸었으나 새 수량의 총액은 30,000 + 18,000 + 22,000 = 70,000원이어야 하지만, 화면에는 수정 전 총액 88,000원이 그대로 출력된다

#### 5. Cancel Order — `[12:10]`
![Cancel Order](screenshots/5_cancel_order.png)

13번 주문(남주혁, 130,000원, `Waiting`)의 상세 정보를 보여 준 뒤 `Order canceled.`로 취소했다. 다음 메뉴 화면(6번 캡처)에서 `Waiting`이 22에서 21로 줄어든 것을 볼 수 있다.

#### 6. Start Cooking — `[12:20]`
![Start Cooking](screenshots/6_start_cooking.png)

2번 주문(이서연, `Waiting`)을 골라 `Start cooking for 이서연.`이 출력되었다. 이 주문은 `Cooking` 상태가 되고 남은 조리 시간 30분이 메뉴가 표시될 때마다 10분씩 줄어든다.

#### 7. Kitchen Status Report — `[11:20]` (영상 촬영 이후 수정한 코드로 실행)
![Kitchen Status Report 1](screenshots/7_status_report_1.png)
![Kitchen Status Report 2](screenshots/7_status_report_2.png)

14번 주문(수지)만 조리를 시작한 상태에서 리포트를 출력했다.
- 상태별 건수: 전체 20건 중 `Waiting` 19, `Cooking` 1, `Completed` 0
- 매출: 완료된 주문이 없어 확정 매출은 0원이고, 미완료 예상 매출은 20건 합계인 1,852,000원이다.
- 메뉴별 수량: 스테이크 30, 파스타 26, 피자 22개. 20건의 수량을 더한 값과 같다.
- 주문 목록: 완료 주문은 `None.`이고, 미완료 목록에는 20건이 모두 나온다. 14번은 `Cooking - 20 min left`로 표시된다.
- Top 3: 금액 순으로 [5] 정우성 158,000원, [19] 이도현 140,000원, [13] 남주혁 130,000원이다.

#### 8. Print Receipt — `[11:00]`
![Print Receipt](screenshots/8_print_receipt.png)

1번 주문(김민수)의 영수증이다. 주문한 스테이크 2개(60,000원)와 파스타 1개(18,000원)만 나오고, 0개인 피자는 출력하지 않는다. 총액은 78,000원이다.

#### 변경된 orders.txt
![orders.txt 1](screenshots/orders_txt_1.png)
![orders.txt 2](screenshots/orders_txt_2.png)

변경된 `orders.txt` 전체 화면이다. 10번 주문(28–30줄)이 4번 Edit Order 캡처에서 수정한 내용으로 바뀌었고, 나머지 19건은 원본과 같다.

| | 변경 전 | 변경 후 |
|---|---|---|
| 이름 | 손예진 | 서지훈 |
| 메모 | 아이용 식기류 미리 세팅 부탁드립니다. | 배고픕니다 |
| 수량 (스테이크 파스타 피자) | 1 2 1 | 1 1 1 |

