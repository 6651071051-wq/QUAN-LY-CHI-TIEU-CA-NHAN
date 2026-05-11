#include <stdio.h>
#include <stdlib.h> //dùng hàm malloc, free
#include <string.h> //dùng hàm strcpy

// Định nghĩa các mã màu (Chương 5)
#define TEXT_RED    "\033[31m"
#define TEXT_GREEN  "\033[32m"
#define TEXT_YELLOW "\033[33m"
#define TEXT_CYAN   "\033[36m"
#define RESET       "\033[0m"
#define BOLD        "\033[1m"

//Mảng hằng chứa các danh mục chi tiêu cố định
const char* CATEGORIES[] = {"An uong", "Di lai", "Mua sam", "Nha o", "Y te", "Luong/Thuong", "Khac"};

//Định nghĩa cấu trúc một giao dịch (Chương 3)
typedef struct {
    int d, m, y;          //Ngày, tháng, năm
    char purpose[50];     //Nội dung/mục đích giao dịch
    int category_idx;     //Chỉ số danh mục (0-6)
    float amount;         //Số tiền giao dịch
    int type;             //Loại: 1 là Thu nhập, 0 là Chi tiêu
} Transaction;
typedef struct Node {
    Transaction data;    
    struct Node* next;   
} Node;
float initial_balance = 0; 

void addNode(Node** head, Transaction t) {
// Cấp phát bộ nhớ động cho một Node mới
    Node* newNode = (Node*)malloc(sizeof(Node));
    if(!newNode) 
	return;   // Nếu máy hết bộ nhớ thì thoát hàm
    
    newNode->data = t;      // Gán dữ liệu giao dịch vào Node mới
    newNode->next = *head;  // Cho Node mới trỏ đến Node đầu hiện tại
    *head = newNode;        // Cập nhật lại Node đầu là Node vừa tạo
}
void input(Node** head) {
    Transaction t; //Biến tạm thời để lưu dữ liệu vừa nhập
    printf("\n" BOLD TEXT_CYAN ">>> NHAP GIAO DICH MOI <<<" RESET "\n");
    
    printf("Ngay Thang Nam: "); scanf("%d %d %d", &t.d, &t.m, &t.y);
    printf("Loai (1: Thu, 0: Chi): "); scanf("%d", &t.type);
    
    // Hiển thị danh sách các mục để người dùng chọn số
    printf(TEXT_YELLOW "Chon danh muc (0-6):\n" RESET);
    for(int i=0; i<7; i++) printf("%d.%s  ", i, CATEGORIES[i]);
    printf("\nLua chon: "); scanf("%d", &t.category_idx);
    // Nếu chọn mục 6 (Khac) thì cho phép tự gõ nội dung, ngược lại lấy từ mảng hằng
    if (t.category_idx == 6) {
        printf("Noi dung chi tiet: "); scanf(" %[^\n]", t.purpose);
    } else {
        strcpy(t.purpose, CATEGORIES[t.category_idx]); // Sao chép chuỗi từ mảng CATEGORIES
    }
    printf("So tien: "); scanf("%f", &t.amount);
    
    addNode(head, t); // Gọi hàm addNode để lưu vào bộ nhớ
    printf(TEXT_GREEN ">> Da cap nhat vao danh sach!\n" RESET);
}
// Hàm duyệt danh sách và hiển thị lịch sử ra màn hình
void displayHistory(Node* head) {
    printf("\n" BOLD TEXT_YELLOW "========== KET QUA HIEN THI (NHIEM VU CUA ONG) ==========" RESET "\n");
    printf(BOLD "So du ban dau: %.2f" RESET "\n", initial_balance); // In số dư gốc
    printf("----------------------------------------------------------\n");
    printf(BOLD "%-12s | %-15s | %10s | %s" RESET "\n", "Ngay", "Noi dung", "So tien", "Loai");
    
    Node* temp = head; // Dùng con trỏ tạm để duyệt từ đầu danh sách
    while(temp) {      // Vòng lặp chạy cho đến khi gặp NULL (hết danh sách)
        printf("%02d/%02d/%d | %-15s | %10.2f | %s\n", 
            temp->data.d, temp->data.m, temp->data.y, 
            temp->data.purpose, 
            temp->data.amount,
            // Dùng toán tử 3 ngôi để in màu: Thu (Xanh), Chi (Đỏ)
            (temp->data.type == 1) ? TEXT_GREEN "THU" RESET : TEXT_RED "CHI" RESET);
        
        temp = temp->next;
    }
    printf("----------------------------------------------------------\n");
}

int main() {
    Node* head = NULL; // Khởi tạo danh sách liên kết rỗng

    printf(BOLD TEXT_CYAN "MENU" RESET "\n");
    printf("Nhap so du ban dau de bat dau: "); 
    scanf("%f", &initial_balance); // Nhập số dư gốc ban đầu
    
    input(&head); // Nhập giao dịch lần 1
    input(&head); // Nhập giao dịch lần 2
    
    displayHistory(head); //xuất kq
    // Giải phóng bộ nhớ động trước khi kết thúc chương trình
    while(head) {
        Node* t = head;     // Giữ nút hiện tại
        head = head->next;  // Nhảy sang nút tiếp theo
        free(t);            // Giải phóng nút vừa giữ
    }
    
    return 0; // Kết thúc chương trình
}