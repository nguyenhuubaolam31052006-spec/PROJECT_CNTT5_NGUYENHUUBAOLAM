#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

#define MAX_ACCOUNT 100
#define MAX_TRANS   200

typedef struct{
	char accountId[20];
	char fullName[50];
	char phone[15];
	double balance;
	int status;
}Account;

typedef struct{
	char transId[20];
	char senderId[20];
	char receiverId[20];
	double amount;
	char type[10];
	char date[20];
} Transaction;

void trim(char *s) {
    if (s == NULL) return;
    char *start = s;
    while (*start && isspace((unsigned char)*start)) start++;
    if (start != s) memmove(s, start, strlen(start) + 1);

    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[len - 1] = '\0';
        len--;
    }
}

void printAccountRow(const Account *acc) {
    printf("| %-10s | %-20s | %-12s | %10.2lf | %-10s |\n",
           acc->accountId,
           acc->fullName,
           acc->phone,
           acc->balance,
           acc->status == 1 ? "Hoat dong" : "Khoa");
}

int findAccountIndex(Account *accounts, int size, const char *accountId) {
	int i;
    for (i = 0; i < size; i++) {
        if (strcmp(accounts[i].accountId, accountId) == 0) {
            return i;
        }
    }
    return -1;
}

int findPhoneIndex(Account *accounts, int size, const char *phone) {
	int i;
    for (i = 0; i < size; ++i) {
        if (strcmp(accounts[i].phone, phone) == 0) {
            return i;
        }
    }
    return -1;
}

int inputInt(const char *prompt, int *value) {
    char buffer[100];
    char *endptr;
    
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return 0;
        }

        buffer[strcspn(buffer, "\n")] = 0;
        
        if (strlen(buffer) == 0) {
            printf("Vui long nhap mot so nguyen.\n");
            continue;
        }
        int isValid = 1;
        int i;
        for (i = 0; buffer[i] != '\0'; i++) {
            if (i == 0 && (buffer[i] == '+' || buffer[i] == '-')) {
                continue;
            }
            if (!isdigit((unsigned char)buffer[i])) {
                isValid = 0;
                break;
            }
        }
        
        if (!isValid) {
            printf("Loi: Ban da nhap chu hoac ky tu khong hop le. Vui long nhap lai mot so nguyen.\n");
            continue;
        }
        
        long temp = strtol(buffer, &endptr, 10);
        if (*endptr != '\0') {
            printf("Loi: Gia tri nhap vao khong phai la so nguyen hop le.\n");
            continue;
        }
        
        *value = (int)temp;
        return 1;
    }
}

int inputDouble(const char *prompt, double *value) {
    char buffer[100];
    char *endptr;
    
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return 0;
        }
        
        buffer[strcspn(buffer, "\n")] = 0;
        
        if (strlen(buffer) == 0) {
            printf("Vui long nhap mot so thuc.\n");
            continue;
        }
        
        double temp = strtod(buffer, &endptr);
        if (*endptr != '\0' && *endptr != '\n') {
            printf("Loi: Ban da nhap chu hoac ky tu khong hop le. Vui long nhap lai mot so thuc.\n");
            continue;
        }
        
        *value = temp;
        return 1;
    }
}

int isDigitsOnly(const char *str) {
	int i;
    if (str == NULL || *str == '\0') {
        return 0;
    }
    for ( i = 0; str[i] != '\0'; i++) {
        if (!isdigit((unsigned char)str[i])) {
            return 0;
        }
    }
    return 1;
}

/* isValidFullName: trim -> must not be empty -> only letters, space or ' allowed -> must have >=1 letter */
int isValidFullName(const char *str) {
    if (str == NULL) return 0;
    char buf[256];
    strncpy(buf, str, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';
    trim(buf);

    if (buf[0] == '\0') return 0; /* r?ng sau khi trim => invalid */

    int i;
    int hasLetter = 0;
    for (i = 0; buf[i] != '\0'; i++) {
        unsigned char ch = (unsigned char)buf[i];
        if (isalpha(ch)) {
            hasLetter = 1;
            continue;
        }
        if (ch == ' ' || ch == '\'') continue;
        return 0; /* ki tu khong hop le */
    }
    return hasLetter; /* true n?u c? ?t nh?t 1 ch? c?i */
}

int isValidPhone(const char *str) {
    size_t len = strlen(str);
    if (len < 10 || len >= 11) {
        return 0;
    }
    return isDigitsOnly(str);
}

void sortByName(Account *accounts, int size){
    int i, j;
    Account tmp;
    if(size < 2){
        printf("Danh sach qua it de sap xep\n");
        return;
    }

    for(i = 0; i < size - 1 ; i++){
        for(j = i + 1; j < size ; j++){
            if(strcmp(accounts[i].fullName, accounts[j].fullName) > 0){
                tmp = accounts[i];
                accounts[i] = accounts[j];
                accounts[j] = tmp;
            }
        }
    }
    printf("Sap xep theo ten (A-Z) thanh cong\n");
}

/* NEW ACCOUNT - khong chap nhan full whitespace names */
void newAccount(Account *accounts, int *size) {
    int n;
    
    if (!inputInt("Nhap so luong tai khoan can them moi: ", &n)) {
        printf("Khong the doc du lieu.\n");
        return;
    }

    if (n <= 0) {
        printf("So luong phai > 0.\n");
        return;
    }
    if (*size + n > MAX_ACCOUNT) {
        printf("Vuot qua so luong tai khoan toi da (%d).\n", MAX_ACCOUNT);
        return;
    }
	int i;
    for ( i = 0; i < n; i++) {
        Account acc;
        printf("----- Nhap tai khoan thu %d -----\n", i + 1);

        while (1) {
            printf("Nhap id (toi da 19 ky tu): ");
            fgets(acc.accountId, sizeof(acc.accountId), stdin);
            acc.accountId[strcspn(acc.accountId, "\n")] = 0;

            trim(acc.accountId);

            if (strlen(acc.accountId) == 0) {
                printf("accountId khong duoc rong.\n");
                continue;
            }
            if (!isDigitsOnly(acc.accountId)) {
                printf("accountId chi duoc gom cac chu so (0-9).\n");
                continue;
            }
            if (findAccountIndex(accounts, *size + i, acc.accountId) != -1) {
                printf("accountId da ton tai, vui long nhap lai.\n");
                continue;
            }
            break;
        }

        while (1) {
            printf("Nhap ho va ten: ");
            fgets(acc.fullName, sizeof(acc.fullName), stdin);
            acc.fullName[strcspn(acc.fullName, "\n")] = 0;
            trim(acc.fullName);
            if (!isValidFullName(acc.fullName)) {
                printf("Ho ten chi duoc chua chu cai, dau cach hoac dau '. Vui long nhap lai.\n");
                continue;
            }
            break;
        }

        while (1) {
            printf("Nhap so dien thoai: ");
            fgets(acc.phone, sizeof(acc.phone), stdin);
            acc.phone[strcspn(acc.phone, "\n")] = 0;
            trim(acc.phone);

            if (strlen(acc.phone) == 0) {
                printf("So dien thoai khong duoc rong.\n");
                continue;
            }
            if (!isValidPhone(acc.phone)) {
                printf("So dien thoai phai gom 10 chu so va khong chua ky tu khac.\n");
                continue;
            }
            if (findPhoneIndex(accounts, *size + i, acc.phone) != -1) {
                printf("So dien thoai da ton tai, vui long nhap lai.\n");
                continue;
            }
            break;
        }

        acc.balance = 10000000000000; 
        acc.status  = 1;  

        accounts[*size + i] = acc;
        printf("Them tai khoan thu %d thanh cong.\n", i + 1);
    }

    *size += n;
}

void updateAccount(Account *accounts, int size) {
    char id[20];
    int idx;

    if (size == 0) {
        printf("Chua co tai khoan nao de cap nhat.\n");
        return;
    } 

    // Nhap account ID va kiem tra ton tai
    while(1){
        printf("Nhap account ID can chinh sua: ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = 0;
        trim(id);

        idx = findAccountIndex(accounts, size, id);
        if (idx == -1) {
            printf("Khong tim thay account ID nay trong he thong.\n");
            continue;
        }
        break;
    }
    
    Account *account = &accounts[idx];
    printf("Thong tin hien tai:\n");
    printf("Ho ten: %s\n", account->fullName);
    printf("So dien thoai: %s\n", account->phone);
    printf("So du: %.2lf\n", account->balance);
    printf("Trang thai: %s\n", account->status == 1 ? "Hoat dong" : "Khoa");

    // Cap nhat ho va ten
    char buffer[50];
    while(1){
        printf("Nhap ho va ten moi (bo trong neu giu nguyen): ");
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = 0;
        trim(buffer);

        if(strlen(buffer) == 0){
            // Bo trong -> giu nguyen
            break;
        }

        if(!isValidFullName(buffer)){
            printf("Ho ten chi duoc chua chu cai, dau cach hoac dau '. Vui long nhap lai.\n");
            continue;
        }

        strcpy(account->fullName, buffer);
        break;
    }

    // Cap nhat so dien thoai
    while(1) {
        printf("Nhap so dien thoai moi (bo trong neu giu nguyen): ");
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = 0;
        trim(buffer);

        if (strlen(buffer) == 0) {
            // Bo trong -> giu nguyen
            break;
        }

        if (!isValidPhone(buffer)) {
            printf("So dien thoai phai gom 10 chu so va khong chua ky tu khac. Vui long nhap lai.\n");
            continue;
        }

        if (findPhoneIndex(accounts, size, buffer) != -1) {
            printf("So dien thoai nay da ton tai. Vui long nhap lai.\n");
            continue;
        }

        strncpy(account->phone, buffer, sizeof(account->phone) - 1);
        account->phone[sizeof(account->phone) - 1] = '\0';
        break;
    }

    printf("Cap nhat tai khoan thanh cong.\n");
}

void changeStatus(Account *accounts, int *size) {
    int i, idx;
    if (*size == 0) {
        printf("Chua co tai khoan nao.\n");
        return;
    }
    char id[20];
    while(1){
        printf("Nhap account ID: ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = 0;
        trim(id);

        idx = findAccountIndex(accounts, *size, id);
        if (idx == -1) {
            printf("Khong tim thay account.\n");
            continue;
        }
        break;
    }

    Account *acc = &accounts[idx];
    printf("Trang thai hien tai: %s\n", acc->status == 1 ? "Hoat dong" : "Khoa");
    int opt;
    while (1) {
        printf("1. Khoa\n2. Mo khoa\n3. Xoa tai khoan\n");
        if (!inputInt("Moi ban chon (1-3): ", &opt)) {
            printf("Khong the doc du lieu. Vui long thu lai.\n");
            continue;
        }
        if (opt < 1 || opt > 3) {
            printf("Lua chon khong hop le. Vui long nhap lai.\n");
            continue;
        }
        break;
    }

    /* Confirm loop: bat nhap lai neu khong phai 'y'/'Y' hoac 'n'/'N' */
    char confirm[16];
    while (1) {
        printf("Ban co chac chan muon thuc hien? (y/n): ");
        if (fgets(confirm, sizeof(confirm), stdin) == NULL) {
            printf("Loi doc du lieu. Huy thao tac.\n");
            return;
        }
        confirm[strcspn(confirm, "\n")] = 0;

        if (strcmp(confirm, "y") == 0 || strcmp(confirm, "Y") == 0) {
            /* Thuc hien hanh dong */
            if (opt == 1) {
                acc->status = 0;
                printf("Tai khoan da duoc KHOA.\n");
            } else if (opt == 2) {
                acc->status = 1;
                printf("Tai khoan da duoc MO.\n");
            } else if (opt == 3) {
                for (i = idx; i < *size - 1; i++) {
                    accounts[i] = accounts[i + 1];
                }
                (*size)--;
                printf("Da xoa tai khoan.\n");
            } else {
                printf("Lua chon khong hop le.\n");
            }
            return;
        }

        if (strcmp(confirm, "n") == 0 || strcmp(confirm, "N") == 0) {
            printf("Da huy thao tac.\n");
            return;
        }

        /* Khong hop le -> yeu cau nhap lai */
        printf("Lua chon khong hop le. Vui long nhap 'y' hoac 'n'.\n");
    }
}
void searchAccount(Account *accounts, int size) {
	int i;
    if (size == 0) {
        printf("Chua co tai khoan nao.\n");
        return;
    }
    int opt;
    while(1){
    	printf("1. Tra cuu theo ID\n2. Tra cuu theo ten(Gan dung)\n");

   		if (!inputInt("Lua chon: ", &opt)) {
       		printf("Khong the doc du lieu.\n");
        	return;
    	}	
    	if(opt < 1 || opt > 2){
    		printf("Lua chon khong hop le vui long nhap lai\n");
    		continue;
		}
		break;
	}
    
    if (opt == 1) {
        char id[20];
        while (1) {
            printf("Nhap accountId: ");
            fgets(id, sizeof(id), stdin);
            id[strcspn(id, "\n")] = 0;
            trim(id);
            if (!isDigitsOnly(id)) {
                printf("accountId chi duoc gom cac chu so (0-9).\n");
                continue;
            }
            break;
        }

        int idx = findAccountIndex(accounts, size, id);
        if (idx == -1) {
            printf("Khong tim thay.\n");
        } else {
            printf("Ket qua:\n");
            printAccountRow(&accounts[idx]);
        }
    	} else if (opt == 2) {
      		char name[50];
        	printf("Nhap ten: ");
        	fgets(name, sizeof(name), stdin);
        	name[strcspn(name, "\n")] = 0;
        	trim(name);

        	int found = 0;
        	printf("Ket qua tim kiem:\n");
        	for (i = 0; i < size; i++) {
            	if (strstr(accounts[i].fullName, name) != NULL) {
                	printAccountRow(&accounts[i]);
                	found = 1;
            	}
        	}
        if (!found) {
            printf("Khong tim thay.\n");
        }
    } else {
        printf("Lua chon khong hop le (vui long chon 1 hoac 2).\n");
    }
}
    
void initSampleData(Account *accounts, int *size) {
    Account sampleAccounts[15] = {
        {"01", "Nguyen Van An", "0912345678", 300000, 1},
        {"02", "Tran Thi Binh", "0912345679", 100000, 1},
        {"03", "Le Van Cuong", "0912345680", 200000, 1},
        {"04", "Pham Thi Dung", "0912345681", 150000, 1},
        {"05", "Hoang Van Dung", "0912345682", 149000, 1},
        {"06", "Vu Thi Phuong", "0912345683", 3600000, 1},
        {"07", "Dao Van Giang", "0912345684", 10000000, 1},
        {"08", "Bui Thi Hoa", "0912345685", 2000000, 1},
        {"09", "Dang Van Hung", "0912345686", 30000000, 1},
        {"10", "Ngo Thi Lan", "0912345687", 4023821, 1},
        {"11", "Phan Van Minh", "0912345688",57891325, 1},
        {"12", "Truong Thi Nga", "0912345689",534524132, 1},
        {"13", "Do Van Oanh", "0912345690", 42783962, 1},
        {"14", "Nguyen Phung", "0912345691", 8906734562, 1},
        {"15", "Le Van Quang", "0912345692", 4768234564, 1}
    };
    int i;
    for (i = 0; i < 15; i++) {
        accounts[*size + i] = sampleAccounts[i];
    }
    
    *size += 15;
    printf("Da khoi tao 15 tai khoan mau.\n");
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void printAccount(Account *accounts, int size){
    int i;
    if(size <= 0){
        printf("Danh sach trong, moi ban nhap thong tin khach hang vao danh sach\n");
        return;
    }
    int pageSize;
    while(1){
    	if (!inputInt("Nhap so luong phan tu muon hien thi tren moi trang: ", &pageSize)) {
        	printf("Khong the doc du lieu. Vui long thu lai.\n");
        	return;
   		}
    	if (pageSize <= 0) {
        	printf("So luong phan tu phai lon hon 0.\n");
        	continue;
    	}
    	break;
	}
    
    int totalPage = (size + pageSize - 1) / pageSize;
    int page;

    while(1){
        printf("Nhap so trang muon xem (1-%d), nhap 0 de thoat: ", totalPage);
        if (!inputInt("", &page)) {
            printf("Khong the doc du lieu. Vui long thu lai.\n");
            continue;
        }
        if(page == 0) {
            printf("Thoat.\n");
            break;
        }
        if(page < 1 || page > totalPage){
            printf("So trang khong hop le. Vui long nhap lai.\n");
            continue;
        }

        int start = (page - 1) * pageSize;
        int end = start + pageSize;
        if(end > size) end = size;

        printf("------------------------- DANH SACH TAI KHOAN (Trang %d/%d) -----------------------------\n",
               page, totalPage);
        printf("| %-10s | %-20s | %-12s | %-10s | %-8s |\n", "ID", "Ho ten", "SDT", "So du", "Trang thai");
        for(i = start ; i < end; i++){
            printAccountRow(&accounts[i]);
        }
    }
}
	
	
void softAccount(Account *accounts, int size){
	int i, j, choice;
	Account tmp;
	if(size < 2){
		printf("Danh sach qua it de sap xep\n");
		return;
	}
	while(1){
		printf("1. Sap xep theo ten(A - Z)\n2. Sap xep theo so du(Giam dan)\n");
			if(!inputInt("Moi ban chon: ", &choice)){
			printf("Du lieu khong hop le");
			return;
		}
		if(choice <= 0 || choice >= 3){
			printf("Khong co lua chon nay vui long chon lai\n");
			continue;
		}
		break;
	}

	if(choice == 1){
    	sortByName(accounts, size);
	}else if(choice == 2){
    for(i = 0; i < size - 1 ; i++){
        for(j = i + 1; j < size ; j++){
            if(accounts[i].balance < accounts[j].balance){
                tmp = accounts[i];
                accounts[i] = accounts[j];
                accounts[j] = tmp;
            }
        }
    }
   	printf("Sap xep theo so du (giam dan) thanh cong\n");
	}
}

void transferMoney(Account *accounts, Transaction *transactions, int size, int *transSize, int *transAutoId){
	int idxSender, idxReceiver;
	char senderId[20], receiverId[20];
	double amount;

	if(size < 2){
		printf("Danh sach khong du de giao dich, khong the giao dich\n");
		return;
	}

	// Nhap ID nguoi gui
	while(1){
		printf("Nhap vao id nguoi gui: ");
		fgets(senderId, sizeof(senderId), stdin);
		senderId[strcspn(senderId, "\n")] = 0;
		trim(senderId);
		if(!isDigitsOnly(senderId)){
			printf("Id chi gom nhung so tu 0 - 9\n");
			continue;
		}
		break;	
	}	

	// Nhap ID nguoi nhan
	while(1){
		printf("Nhap vao id nguoi nhan: ");
		fgets(receiverId, sizeof(receiverId), stdin);
		receiverId[strcspn(receiverId, "\n")] = 0;
		trim(receiverId);
		if(!isDigitsOnly(receiverId)){
			printf("Id chi gom nhung so tu 0 - 9\n");
			continue;
		}
		break;	
	}

	idxSender = findAccountIndex(accounts, size, senderId);
	idxReceiver = findAccountIndex(accounts, size, receiverId);

	if(idxSender == -1 || idxReceiver == -1){
		printf("Khong tim thay id nguoi gui/nhan\n");
		return;
	}
	if(idxSender == idxReceiver){
		printf("Khong the chuyen cho chinh minh\n");
		return;
	}
	if(accounts[idxSender].status != 1 || accounts[idxReceiver].status != 1){
		printf("1 trong 2 tai khoan da bi khoa khong the thuc hien\n");
		return;
	}

	// Nhap so tien hop le
	char amtBuf[100];
	while(1){
		printf("Nhap so tien can chuyen: ");
		if(fgets(amtBuf, sizeof(amtBuf), stdin) == NULL){
			printf("Loi doc du lieu. Vui long thu lai.\n");
			continue;
		}
		amtBuf[strcspn(amtBuf, "\n")] = 0;
		trim(amtBuf);

		if(strlen(amtBuf) == 0){
			printf("So tien khong duoc de trong. Vui long nhap lai.\n");
			continue;
		}

		int valid = 1, dotCount = 0;
		int k;
		for(k=0; amtBuf[k]!='\0'; k++){
			if(amtBuf[k]=='.'){
				dotCount++;
				if(dotCount>1 || k==0 || amtBuf[k+1]=='\0'){ valid=0; break; }
			} else if(!isdigit((unsigned char)amtBuf[k])){
				valid = 0;
				break;
			}
		}
		if(!valid){
			printf("So tien khong hop le. Vui long chi nhap chu so va toi da mot dau '.'\n");
			continue;
		}

		char *endptr = NULL;
		double tmp = strtod(amtBuf, &endptr);
		if(endptr == amtBuf || *endptr != '\0'){
			printf("So tien khong phai la mot so hop le. Vui long nhap lai.\n");
			continue;
		}
		if(tmp <= 0.0){
			printf("So tien phai lon hon 0. Vui long nhap lai.\n");
			continue;
		}
		if(tmp > accounts[idxSender].balance){
			printf("So du khong du (Hien co: %.2lf). Vui long nhap mot so nho hon hoac bang so du.\n", accounts[idxSender].balance);
			continue;
		}

		amount = tmp;
		break; // hop le -> thoat vong lap
	}

	// ---- Xac nhan chuyen tien ----
	char confirm[16];
	while(1){
		printf("Ban co chac chan muon chuyen %.2lf tu %s den %s? (y/n): ", amount, senderId, receiverId);
		if(fgets(confirm, sizeof(confirm), stdin) == NULL){
			printf("Loi doc du lieu. Huy thao tac.\n");
			return;
		}
		confirm[strcspn(confirm, "\n")] = 0;
		if(strcmp(confirm,"y")==0 || strcmp(confirm,"Y")==0){
			break; // thuc hien chuyen tien
		} else if(strcmp(confirm,"n")==0 || strcmp(confirm,"N")==0){
			printf("Da huy giao dich.\n");
			return;
		} else {
			printf("Lua chon khong hop le. Vui long nhap 'y' hoac 'n'.\n");
		}
	}

	// ---- Thuc hien chuyen tien ----
	accounts[idxSender].balance -= amount;
	accounts[idxReceiver].balance += amount;

	if(*transSize < MAX_TRANS){
		Transaction *t = &transactions[*transSize];
		snprintf(t->transId, sizeof(t->transId), "T%04d", (*transAutoId)++);
		strcpy(t->senderId, senderId);
		strcpy(t->receiverId, receiverId);
		t->amount = amount;
		strcpy(t->type, "Transfer");

		(*transSize)++;
	}else{
		printf("Mang giao dich da day, khong the ghi nhan them\n");
	}

	printf("Chuyen khoan thanh cong\n");
}

void printHistory(Transaction *transactions, int transSize){
	if(transSize==0){
		printf("Chua co giao dich nao duoc thuc hien\n");
		return;
	}
	
	char id[20];
	while(1){
		printf("Nhap vao accountId de xem lich su giao dich: ");
		fgets(id, sizeof(id), stdin);
		id[strcspn(id, "\n")] = 0;
		trim(id);
		if(!isDigitsOnly(id)){
			printf("accountId chi gom cac so thu 0 - 9\n");
			continue;
		}
		break;
	}
	int found = 0;
	printf("Lich su giao dich cua accountId = %s: \n", id);
	 printf("| %-8s | %-5s | %-10s | %-10s | %-10s |\n",
           "TransId", "Loai", "From", "To", "So tien");
    printf("--------------------------------------------------------\n");
    int i, isOut, isIn;
    for(i = 0 ; i < transSize; i++){
    	isOut = (strcmp(transactions[i].senderId, id) == 0);
    	isIn = (strcmp(transactions[i].receiverId, id) == 0);
    	
    	if(!isOut && !isIn) continue;
    	
    	const char *direction = isOut ? "OUT" : "IN";
    	found = 1;
    	printf("| %-8s | %-5s | %-10s | %-10s | %10.2lf | %-16s |\n",
               transactions[i].transId,
               direction,
               transactions[i].senderId,
               transactions[i].receiverId,
               transactions[i].amount,
               transactions[i].date);
    	}
    	if(!found){
    		printf("Khong co giao dich lien quan\n");
		}
	}

	
int main(){
	Account accounts[MAX_ACCOUNT];
    Transaction transactions[MAX_TRANS];
    
    int size = 0;
    int transSize  = 0;
    int transAutoId = 1;
	
    initSampleData(accounts, &size);	
    int choice;
    
	do{
		printf("----------------MENU-------------------\n");
		printf("1. Them moi tai khoan\n");
		printf("2. Cap nhat thong tin\n");
		printf("3. Quan ly trang thai(khoa / xoa)\n");
		printf("4. Tra cuu\n");
		printf("5. Danh sach\n");
		printf("6. Sap xep danh sach\n");
		printf("7. Giao dich chuyen khoan\n");
		printf("8. Lich su giao dich\n");
		printf("9. Thoat\n");
		if (!inputInt("Moi ban chon (1-9): ", &choice)) {
            printf("Khong the doc du lieu. Vui long thu lai.\n");
            continue;
        }
		switch(choice){
			case 1:
				newAccount(accounts, &size);
				break;
			case 2:
				updateAccount(accounts, size);
				break;
			case 3:
				changeStatus(accounts, &size);
				break;
			case 4:
				searchAccount(accounts, size);
				break;
			case 5:
				printAccount(accounts, size);
				break;
			case 6:  
				softAccount(accounts, size);
				break;
			case 7:
				transferMoney(accounts, transactions, size, &transSize, &transAutoId); 
				break;
			case 8:
				printHistory(transactions, transSize);
				break;
			case 9:
				printf("Tam biet!!!");
				break;
			default:
				printf("Khong co lua chon nay\n");		
		}
	}while(choice != 9 );
	return 0;
}


    
