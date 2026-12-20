#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

struct Customer{
    char name[30];
    char ID[20];
    int phoneNumber;
};

struct Vehicle{
    char VehicleNumber[20];
    char Model[40];
    int status;
};

struct SparePart{
    char part[30];
    int quantity;
    float price;
};

struct Timetable{
    int Mon[10];
    int Tue[10];
    int Wed[10];
    int Thu[10];
    int Fri[10];
    int Sat[10];
};

struct Appoinment{
    char info[100];
    int date;
    int time;
};

int Integr_check();
int update_data(struct Customer C[],struct Vehicle V[]);              //Evan 
void Customer_info(struct Customer C[],int n);
void Vehicle_info(struct Vehicle V[],int n);
void file_update(struct Customer C[],struct Vehicle V[],int n);
void Search_by_customer(struct Customer C[],struct Vehicle V[],int n,char states[][20]);

bool password_check(char pass[15]);
void Reset_password(char pass[15]);
void password_file(char pass[15]);                                                   //Kavindu
void delete_customer(struct Customer C[],struct Vehicle V[],int n);
void Appoinment_history(struct Appoinment A[],int n);

void inventory_file(struct SparePart S[],int size);
void display_inventory(struct SparePart S[]);                           //Sarmini
void low_stock_check(struct SparePart S[]);
void change_price(struct SparePart S[]);
void spare_part_purchase(struct SparePart S[],float *balance);

void Vehicle_status(struct Vehicle V[],int n,char states[][20],struct Customer C[]);
void update_timetable(struct Timetable T[]);
void display_timetable(struct Timetable T[]);                                       //Thilina
int ServicesPackges();
void change_timetable(struct Timetable T[],int Bill,char Info[30],struct Appoinment A[],int A_no);

bool payments(float *sBalanace,float price);
float System_balance_update();                                                                  //Tinithi
void Report_generation(int Bill,char Info[30],int day,int time,struct Appoinment A[],int A_no);
int Report_update(struct Appoinment A[]);
void buy_parts(struct SparePart S[],float *B);

int main(){

    struct Customer Customers[100];
    struct Vehicle Vehicles[100];                       //Struct creation
    struct SparePart Spareparts[10];
    struct Timetable Table[4];
    struct Appoinment Appoinments[100];

    int mode1,mode2,mode3,appoinment_count,bill;              
    char password[15];
    int C_count = 0;                 
    float System_balance = 0.0;
    char states[4][20] = {"Checked In","Under Repair","Ready for Pickup","Collected"};
    bool pay_check;

    C_count = update_data(Customers,Vehicles);
    password_file(password);
    inventory_file(Spareparts,10);
    System_balance = System_balance_update();               //getting data from the previous runs
    update_timetable(Table);
    appoinment_count = Report_update(Appoinments);

    while(true){
        printf("\n\nPrimeFix Motors Service Center\n\n");
        printf("1. Customer Management\n2. Services\n3. Spare Parts\n4. Billing & payments\n5. Admin\n6. Close System\n\n");
        printf("Choose Mode : ");
        while(true){
            mode1 = Integr_check();
            switch(mode1){                                                       //Mode selecting
                case 1:
                    printf("\n| Customer Management |\n");
                    n1:
                    printf("\n1. New Customer / 2. Search by Customer / 3. Exit\n\nChoose Mode : ");
                    while(true){
                        mode2 = Integr_check();
                        switch(mode2){
                            case 1:
                                Customer_info(Customers,C_count);
                                Vehicle_info(Vehicles,C_count);                         //new customer
                                file_update(Customers,Vehicles,C_count);
                                C_count++;
                                goto n1;
                            case 2:
                                Search_by_customer(Customers,Vehicles,C_count,states);
                                goto n1;
                            case 3:
                                break;
                            default:
                                printf("Invalid Input, Try again :  ");
                                continue;
                        }
                        break;
                    }
                    break;
                case 2:
                    printf("\n| Services |\n");
                    n2:
                    printf("\n1. Services and Package / 2. Vehicle status / 3. Available times / 4. Exit\n\nChoose Mode : ");
                    while(true){
                        mode2 = Integr_check();
                        switch(mode2){
                            case 1:
                                bill = ServicesPackges();
                                if(bill != 0){
                                    pay_check = payments(&System_balance,bill);             //step by step billing process
                                    if(pay_check == true){
                                        char temp;
                                        int C_number;
                                        printf("\nNew Customer (Y/N) :  ");
                                        scanf(" %c",&temp);
                                        while (getchar() != '\n');
                                        if(temp == 'Y' || temp == 'y'){
                                            Customer_info(Customers,C_count);               //new customer
                                            Vehicle_info(Vehicles,C_count);
                                            file_update(Customers,Vehicles,C_count);
                                            C_number = C_count;
                                            C_count++;
                                        }else if(temp == 'N' || temp == 'n'){
                                            Search_by_customer(Customers,Vehicles,C_count,states);
                                            printf("\nEnter Number :  ");
                                            while(true){
                                                C_number = Integr_check();
                                                if(C_number < C_count){                     
                                                    goto Z;
                                                }else{
                                                    continue;
                                                }
                                            }
                                        }
                                        Z:
                                        change_timetable(Table,bill,Customers[C_number].name,Appoinments,appoinment_count);
                                        appoinment_count++;
                                    }
                                }
                                goto n2;
                            case 2:
                                Vehicle_status(Vehicles,C_count,states,Customers);
                                goto n2;
                            case 3:
                                display_timetable(Table);
                                goto n2;
                            case 4:
                                break;
                            default:
                                printf("Invalid Input, Try again :  ");
                                continue;
                        }
                        break;
                    }
                    break;
                case 3:
                    printf("\n| Spare Parts |\n");
                    n4:
                    printf("\n1. Inventory / 2. Low stocks / 3. Parts bulk purchase / 4. Price Changes / 5. Exit\n\nChoose Mode : ");
                    while(true){
                        mode2 = Integr_check();
                        switch(mode2){
                            case 1:
                                display_inventory(Spareparts);
                                goto n4;
                            case 2:
                                low_stock_check(Spareparts);
                                goto n4;
                            case 3:
                                if(password_check(password)){
                                    spare_part_purchase(Spareparts,&System_balance);
                                    goto n4;
                                }else{
                                    return 1;
                                }
                            case 4:
                                if(password_check(password)){
                                     change_price(Spareparts);
                                    goto n4;
                                }else{
                                    return 1;
                                }
                            case 5:
                                break;
                            default:
                                printf("Invalid Input, Try again :  ");
                                continue;
                        }
                       break; 
                    }
                    break;
                case 4:
                    printf("\n| Payemnts |\n");
                    n6:
                    printf("\n1. Full Body wash / 2. Buy parts / 3. Exit\n\nChoose Mode : ");
                    while(true){
                        mode2 = Integr_check();
                        switch(mode2){
                            case 1:
                                printf("\n1. Bike - Rs.600 / 2. Car - Rs.1500 / 3. Suv - Rs. 2500\n\nChoose type :  ");
                                while(true){
                                    mode3 = Integr_check();
                                    switch(mode3){
                                        case 1:
                                            bill = 600;
                                            break;
                                        case 2:
                                            bill = 1500;
                                            break;
                                        case 3:
                                            bill = 2500;
                                            break;
                                        default:
                                            printf("Invalid input, Try again :  ");
                                            continue;
                                    }
                                    break;
                                }
                                if(payments(&System_balance,bill)){
                                    printf("\nPayment succesfull\n");
                                }else{
                                    printf("\nPayment unsuccesfull\n");
                                }
                                goto n6;
                            case 2:
                                buy_parts(Spareparts,&System_balance);
                                goto n6;
                            case 3:
                                break;
                            default:
                                printf("Invalid Input, Try again :  ");
                                continue;
                        }
                       break; 
                    }
                    break;
                case 5:
                    printf("\n| Admin |\n");
                    if(password_check(password)){
                        n5:
                        printf("\n1.Reset Password / 2. Delete Customer Info / 3. System Balance / 4. Appoinment History / 5. Exit\n\nChoose mode :  ");
                            mode2 = Integr_check();
                            switch(mode2){
                                case 1:
                                    Reset_password(password);
                                    goto n5;
                                case 2:
                                    Search_by_customer(Customers,Vehicles,C_count,states);
                                    delete_customer(Customers,Vehicles,C_count);
                                    C_count--;
                                    goto n5;
                                case 3:
                                    printf("\nRs. %.2f\n",System_balance);
                                    goto n5;
                                case 4:
                                    Appoinment_history(Appoinments,appoinment_count);
                                    goto n5;
                                case 5:
                                    break;
                                default:
                                    printf("Invalid Input, Try again :  ");
                                    continue;
                            }
                            break;
                    }else{
                        return 1;
                    }
                    break;
                case 6:
                    return 0;
                default:
                    printf("Invalid Input, Try again :  ");
                    continue;
            }
            break;
        }
    }
    return 0;
}

int Integr_check(){
    int num;
    while (scanf("%d", &num) !=1){                                           //Making sure the input is an integer
        printf("Invalid input, Try again :  ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');
    return num;
}

void Customer_info(struct Customer C[],int n){
    bool valid;
    printf("\nCustomer name (max 30) :  ");
    do {
        valid = true; 
        fgets(C[n].name,sizeof(C[n].name),stdin);
        C[n].name[strcspn(C[n].name,"\n")] = '\0';
        for (int i = 0; i < strlen(C[n].name); i++) {                          //making sure there is no integers in name
            if(isdigit(C[n].name[i])){
                valid = false;
                printf("Only English letters, Try Again :  ");
                break;
            }
        }
        if((strlen(C[n].name) < 3) && valid == true){                          //making sure name is at least 3 letters
            printf("Name must aleast have 3 characters, Try again :  ");
            valid = false;
            continue;
        }
    }while(valid == false);
    printf("Customer ID : ");                                             //Customer id number 
    do{
        valid = true;
        fgets(C[n].ID,sizeof(C[n].ID),stdin);
        C[n].ID[strcspn(C[n].ID,"\n")] = '\0';                                        //making sure there is only digits
        if(strlen(C[n].ID) == 12){
            for(int i = 0; i < strlen(C[n].ID); i++){
                if(isalpha(C[n].ID[i])){
                    valid = false;
                    printf("Wrong format, Try again :  ");
                    break;
                }
            }
        }else if(strlen(C[n].ID) == 10){
            if(C[n].ID[9] != 'X' && C[n].ID[9] != 'x' && C[n].ID[9] != 'v' && C[n].ID[9] != 'V'){
                printf("Last letter should be X or V :  ");
                valid = false;                                              //Last letter validation
            }
            for(int i = 0; i < (strlen(C[n].ID) - 1); i++){
                if(isalpha(C[n].ID[i])){
                    valid = false;
                    printf("Wrong format, Try again :  ");
                    break;
                }
            }
        }else{
            printf("Invalid Input, Try again :  ");
            valid = false;
        }
    }while(valid == false);
    printf("Customer Phone Number: ");
    do{
        valid = true;                                                       //customer phone number
        C[n].phoneNumber = Integr_check();
        if(C[n].phoneNumber < 700000000 || C[n].phoneNumber > 799999999){
            valid = false;
            printf("Invalid Input, Try again : ");
        }
    }while(valid == false);
}

void Vehicle_info(struct Vehicle V[],int n){
    char brand[12],model[12],year[10];
    bool valid;
    printf("vehicle Registration Number (AAA-0000):  ");                 //registration number
    while(true){
        fgets(V[n].VehicleNumber,sizeof(V[n].VehicleNumber),stdin);
        V[n].VehicleNumber[strcspn(V[n].VehicleNumber,"\n")] = '\0';
        if((strchr(V[n].VehicleNumber,'-') == NULL) || (strlen(V[n].VehicleNumber) < 6 || strlen(V[n].VehicleNumber) > 9)){          //check for format
            printf("Invalid format, Try again :  ");
            continue;
        }
        break;
    }
    printf("vehicle brand :  ");
    do{
        valid = true;
        fgets(brand,sizeof(brand),stdin);
        brand[strcspn(brand,"\n")] = '\0';
        for (int i = 0; brand[i] != '\0'; i++){                                //only allow letters fro brand
            if (!isalpha(brand[i])){
                valid = false;
                printf("Only English letters :  ");
                break;
            }
        }
    }while(valid == false);
    printf("Vehicle model :  ");
    fgets(model,sizeof(model),stdin);                                           //model
    model[strcspn(model,"\n")] = '\0';
    printf("vehicle Year :  ");
    do{
        valid = true;
        fgets(year,sizeof(year),stdin);
        year[strcspn(year,"\n")] = '\0';
        if(strlen(year) != 4){
            valid = false;
            printf("Invalid Input, Try again :  ");                             //only 4 digits are allowed
            continue;
        }
        for (int i = 0; year[i] != '\0'; i++){
            if (isalpha(year[i])){
                valid = false;
                printf("Only Numbers :  ");
                break;
            }
        }
    }while(valid == false);
    strcat(V[n].Model,brand);
    strcat(V[n].Model," / ");
    strcat(V[n].Model,model);
    strcat(V[n].Model," / ");
    strcat(V[n].Model,year);
    V[n].status = 0;
}

void file_update(struct Customer C[],struct Vehicle V[],int n){
    FILE *file1 = fopen("database\\Names.txt","a");
    fprintf(file1,"%s\n",C[n].name);
    fclose(file1);                                                           //updating data files with new customer data
    FILE *file2 = fopen("database\\ID.txt","a");
    fprintf(file2,"%s\n",C[n].ID);
    fclose(file2);
    FILE *file3 = fopen("database\\PhoneNumber.txt","a");
    fprintf(file3,"%010d\n",C[n].phoneNumber);
    fclose(file3);
    FILE *file4 = fopen("database\\VehicleNo.txt","a");
    fprintf(file4,"%s\n",V[n].VehicleNumber);
    fclose(file4);
    FILE *file5 = fopen("database\\Model.txt","a");
    fprintf(file5,"%s\n",V[n].Model);
    fclose(file5);
    FILE *files6 = fopen("database\\Status.txt","a");
    fprintf(files6,"%d\n",V[n].status);
    fclose(files6);
}

void Search_by_customer(struct Customer C[],struct Vehicle V[],int n,char states[][20]){
    char x[30];
    bool check;
    char SearchMore;
    do{
    check = false;
    printf("\nCustomer Name :  ");
    jump:                             //compare names in the struct
    fgets(x,sizeof(x),stdin);
    x[strcspn(x,"\n")] = '\0';
    printf("\n");
    for(int z = 0; z < strlen(x); z++){
        if(!isalpha(x[z]) && x[z] != ' '){
            printf("Invalid input, Try again :  ");
            goto jump;
        }
    }
    printf("-----------------------------------------------------------------------------------------------------------------------------\n");
    printf("%-5s %-24s %-15s %-34s %-16s %-13s %-12s\n",
        "No.",
        "Customer Name",
        "Vehicle ID",
        "Vehicle Model",
        "ID number",
        "Phone",
        "Status");
    printf("-----------------------------------------------------------------------------------------------------------------------------\n");
    for(int i = 0; i < n; i++){
        if(strstr(C[i].name,x) != NULL){
            printf("(%02d) - %-20s - [ %s ] - [%-30s]",i,C[i].name,V[i].VehicleNumber,V[i].Model);
            printf(" - [%-13s] - [%010d] - [%s]\n",C[i].ID,C[i].phoneNumber,states[V[i].status]);                   //print info
            check = true;
        }
    }
    if(check == false){
        printf("Not found\n");
    }
    printf("-----------------------------------------------------------------------------------------------------------------------------\n");
    printf("\nSearch Another ? (Y/N) :  ");
    scanf(" %c",&SearchMore);
    if(SearchMore != 'Y' && SearchMore != 'y'){             //search another or not
        break;
    }
    while (getchar() != '\n');
    }while(true);
}

int update_data(struct Customer C[],struct Vehicle V[]){
    char buffer[100] = {0};
    int n = 0;
    FILE *f1 = fopen("database\\Names.txt","r");
    while(fgets(buffer,sizeof(buffer),f1) != NULL){                             //get stored data from files into the structs
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(C[n].name,buffer);
        n++;
    }
    fclose(f1);
    FILE *f2 = fopen("database\\ID.txt","r");
    for(int i = 0; i < n; i++){
        fgets(buffer,sizeof(buffer),f2);
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(C[i].ID,buffer);
    }
    fclose(f2);
    FILE *f3 = fopen("database\\PhoneNumber.txt","r");
    for(int i = 0; i < n; i++){
        fgets(buffer,sizeof(buffer),f3);
        buffer[strcspn(buffer, "\n")] = '\0';
        C[i].phoneNumber = strtol(buffer, NULL, 10);
    }
    fclose(f3);
    FILE *f4 = fopen("database\\VehicleNo.txt","r");
    for(int i = 0; i < n; i++){
        fgets(buffer,sizeof(buffer),f4);
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(V[i].VehicleNumber,buffer);
    }
    fclose(f4);
    FILE *f5 = fopen("database\\Model.txt","r");
    for(int i = 0; i < n; i++){
        fgets(buffer,sizeof(buffer),f5);
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(V[i].Model,buffer);
    }
    fclose(f5);
    FILE *f6 = fopen("database\\Status.txt","r");
    for(int i = 0; i < n; i++){
        fgets(buffer,sizeof(buffer),f6);
        buffer[strcspn(buffer, "\n")] = '\0';
        V[i].status = atoi(buffer);
    }
    fclose(f6);
    return n;
}

bool password_check(char pass[15]){
    char input[15];
    printf("\nEnter your password :  ");
    for(int i = 1; i < 4; i++){
        fgets(input,sizeof(input),stdin);                           //password validation
        input[strcspn(input,"\n")] = '\0';
        if(!strcmp(input,pass)){
            printf("\nAdmin login Successfull\n");
            return true;
        }else{
            if(i != 3){
                printf("Wrong password (%d attempts left) :  ",3 - i);              //close system if multiple failed attempts
            }else{
                printf("\nToo many wrong attempts");
                return false;
            }
        }
    }
}

void Reset_password(char pass[15]){
    char new[15],new2[15];
    printf("\nEnter New password (8 charcters) :  ");                   //Reset current password
    while(true){
        fgets(new,sizeof(new),stdin);
        new[strcspn(new,"\n")] = '\0';
        if(strlen(new) == 8){
            printf("Re-Enter :  ");
            fgets(new2,sizeof(new2),stdin);
            new2[strcspn(new2,"\n")] = '\0';
            if(!strcmp(new,new2)){
                printf("Successfuly changed your password\n");
                strcpy(pass,new);                   
                FILE *passfile2 = fopen("System\\password.txt","w");            //update password file
                fprintf(passfile2,"%s",new);
                fclose(passfile2);
            }else{
                printf("Passwords Don't match");
            }
            return;
        }else if(strlen(new) > 8){
            printf("Too long :  ");
        }else{
            printf("Too short :  ");
        }
        
    }
}

void password_file(char pass[15]){
    char buffer[15];
    FILE *passfile = fopen("System\\password.txt","r");         //Get password from file at the beggining
    fgets(buffer,sizeof(buffer),passfile) ;                       
    buffer[strcspn(buffer, "\n")] = '\0';
    strcpy(pass,buffer);
    fclose(passfile);
}

void delete_customer(struct Customer C[],struct Vehicle V[],int n){
    int no;
    printf("\nDeleting Customer's number :  ");
    no = Integr_check();
    for(int i = no; i < n - 1; i++){                    //deleting data of the choosen customer
        strcpy(C[i].name,C[i+1].name);
        strcpy(C[i].ID,C[i+1].ID);
        C[i].phoneNumber = C[i+1].phoneNumber;
        strcpy(V[i].VehicleNumber,V[i+1].VehicleNumber);
        strcpy(V[i].Model,V[i+1].Model);
        V[i].status = V[i + 1].status;
    }
    FILE *deletefile1 = fopen("database\\Names.txt","w");
    fclose(deletefile1);
    FILE *deletefile2 = fopen("database\\ID.txt","w");            //clear existing data from files
    fclose(deletefile2);
    FILE *deletefile3 = fopen("database\\PhoneNumber.txt","w");
    fclose(deletefile3);
    FILE *deletefile4 = fopen("database\\VehicleNo.txt","w");
    fclose(deletefile4);
    FILE *deletefile5 = fopen("database\\Model.txt","w");
    fclose(deletefile5);
    FILE *deletefile6 = fopen("database\\Status.txt","w");
    fclose(deletefile6);
    for(int x = 0; x < n - 1; x++){
        file_update(C,V,x);                                 //update files with changed data
    }
}

void inventory_file(struct SparePart S[],int size){
    FILE *infile = fopen("Inventory\\quantity.txt","r");
    char buffer[100] = {0};
    for(int i = 0 ; i < size; i++){
        fgets(buffer,sizeof(buffer),infile);                    //Copy spare part data from files into structs
        buffer[strcspn(buffer, "\n")] = '\0';
        S[i].quantity = atoi(buffer);
    }
    fclose(infile);
    FILE *infile2 = fopen("Inventory\\part.txt","r");
    for(int i = 0 ; i < size; i++){
        fgets(buffer,sizeof(buffer),infile2);
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(S[i].part,buffer);
    }
    fclose(infile2);
    FILE *infile3 = fopen("Inventory\\price.txt","r");
    for(int i = 0 ; i < size; i++){
        fgets(buffer,sizeof(buffer),infile3);
        buffer[strcspn(buffer, "\n")] = '\0';
        S[i].price = atof(buffer);
    }
    fclose(infile3);
}

void display_inventory(struct SparePart S[]){
    printf("\n");
    printf("=========================================================\n");
    printf("%-5s %-18s %-10s %-10s\n", " No", "Part Name", "Quantity", "Price (Rs.)");
    printf("=========================================================\n");
    for(int i = 0; i < 10; i++){
        printf("(%02d) %-20s %-10d Rs. %-10.2lf\n",i+1,S[i].part, S[i].quantity, S[i].price);       //display whole inventory
    }
    printf("=========================================================\n");

}

void low_stock_check(struct SparePart S[]){
    bool x = false;
    printf("\n");
    for(int i = 0; i < 10; i++){
        if(S[i].quantity < 50){
            printf("%s - %d\n",S[i].part,S[i].quantity);                    //displaying parts where quanitiy is less than 50
            x = true;
        }
    }
    if(x == false){
        printf("No Low stock alerts\n");
    }
}

void change_price(struct SparePart S[]){
    float newPrice;
    int num;
    display_inventory(S);
    printf("\nEnter item number to change :  ");          //selecting item to change                 
    while(true){
        num = Integr_check();
        if(num < 11 && num > 0){
            break;
        }
        printf("Invalid Input, Try again :  ");
    }
    printf("Enter new price :  ");
    while (scanf("%f", &newPrice) !=1){                                           
        printf("Invalid input, Try again :  ");             //new price
        while (getchar() != '\n');
    }
    S[num - 1].price = newPrice;
    FILE *priceFile = fopen("Inventory\\price.txt","w");                //updating relevant struct and file
    for(int i = 0; i < 10; i++){
        fprintf(priceFile,"%.2lf\n",S[i].price);
    }
    fclose(priceFile);
}

void spare_part_purchase(struct SparePart S[],float *balance){
    int num,amount;
    char answer;
    display_inventory(S);
    printf("\nEnter item number to buy (balance Rs. %.2f) :  ",*balance);     //bulk purchase parts for store
    while(true){
        num = Integr_check();
        if(num < 11 && num > 0){
            break;
        }
        printf("Invalid Input, Try again :  ");
    }
    printf("Enter amount :  ");
    while (scanf("%d", &amount) !=1){                                           
        printf("Invalid input, Try again :  ");
        while (getchar() != '\n');
    }
    num--;
    printf("\nRs. %.2f  X  %d  =  Rs. %.2f  Confirm (Y/N) : ",S[num].price,amount,S[num].price*amount);     //total calculation
    scanf(" %c",&answer);
    if(answer == 'Y' || answer == 'y'){
        if(*balance > S[num].price*amount){
            *balance = *balance - S[num].price*amount;                  //updating system balance,structs and files
            S[num].quantity = S[num].quantity + amount;
            FILE *U1 = fopen("Inventory\\quantity.txt","w");
            for(int i = 0; i < 10 ; i++){
                fprintf(U1,"%d\n",S[i].quantity);
            }
            fclose(U1);
            FILE *U2 = fopen("System\\Balance.txt","w");
            fprintf(U2,"%.2f",*balance);
            fclose(U2);
        }else{
            printf("Not enough funds !\n");
        }
    }else{
        printf("Purchase Canceled Succesfully\n");
    }
}

float System_balance_update(){
    char buffer[100] = {0};
    FILE *balanceFile = fopen("System\\Balance.txt","r");
    fgets(buffer,sizeof(buffer),balanceFile);                       //get stored system balance at the start
    buffer[strcspn(buffer, "\n")] = '\0';
    fclose(balanceFile);
    return atof(buffer);
}

void Vehicle_status(struct Vehicle V[],int n,char states[][20],struct Customer C[]){
    char Vnumber[20];
    char option;
    int select;
    printf("\nVehicle Registration Number (AAA-0000):  ");                 //registration number
    while(true){
        fgets(Vnumber,sizeof(Vnumber),stdin);
        Vnumber[strcspn(Vnumber,"\n")] = '\0';
        if((strchr(Vnumber,'-') == NULL) || (strlen(Vnumber) < 6 || strlen(Vnumber) > 9)){          //check for format
            printf("Invalid format, Try again :  ");
            continue;
        }
        break;
    }
    for(int i = 0; i < n; i++){
        if(!strcmp(V[i].VehicleNumber,Vnumber)){
            printf("\n%s - [%s] - [%s] - [%s]\n",C[i].name,V[i].VehicleNumber,V[i].Model,states[V[i].status]);
            printf("\nChange status (Y/N) :  ");
            scanf(" %c",&option);                               //changing vehicle status
            if(option == 'Y' || option == 'y'){
                printf("\n1. Checked In\n2. Under Repair\n3. Ready for Pickup\n4. Collected\n\nState :  ");
                while(true){
                    select = Integr_check();
                    if(select > 0 && select < 5){
                        V[i].status = select - 1;
                        FILE *f7 = fopen("database\\Status.txt","w");   //update file and struct
                        for(int x = 0; x < n; x++){
                            fprintf(f7,"%d\n",V[x].status);
                        }
                        fclose(f7);
                    }else{
                        continue;
                    }
                break;
                }
            }
        }
    }
}

bool payments(float *sBalance,float price){
    float x;
    printf("\nAmount customer gave : Rs. ");
    while(true){
        while (scanf("%f", &x) !=1){                                           //Making sure the input is a float
            printf("Invalid input, Try again :  ");
            while (getchar() != '\n');
        }
        while (getchar() != '\n');
        if(x > 0 && x >= price){
            printf("\n============ BILL ============\n");
            printf("Total : Rs. %.2f\nGave  : Rs. %.2f\n",price,x);
            printf("______________________________\nBalance : Rs. %.2f\n",x - price);
            *sBalance = *sBalance + price;
            FILE *balanceUpdate = fopen("System\\Balance.txt","w");     //balance calculation and updating structs and files
            fprintf(balanceUpdate,"%.2f",*sBalance);
            fclose(balanceUpdate);
            break;
        }else{
            printf("Invalid Amount, Try again : Rs. ");
        }
    }
    return true;
}

void update_timetable(struct Timetable T[]){
    FILE *tableFile = fopen("System\\TimeTable.txt","r");
    char buffer[100] = {0};
    fgets(buffer,sizeof(buffer),tableFile);                         //get stored timetable into the struct at the start
    buffer[strcspn(buffer, "\n")] = '\0';
    for(int i = 0; i < 10; i++){
        T[0].Mon[i] = buffer[i] - '0';
    }
    fgets(buffer,sizeof(buffer),tableFile);
    buffer[strcspn(buffer, "\n")] = '\0';
    for(int i = 0; i < 10; i++){
        T[0].Tue[i] = buffer[i] - '0';
    }
    fgets(buffer,sizeof(buffer),tableFile);
    buffer[strcspn(buffer, "\n")] = '\0';
    for(int i = 0; i < 10; i++){
        T[0].Wed[i] = buffer[i] - '0';
    }
    fgets(buffer,sizeof(buffer),tableFile);
    buffer[strcspn(buffer, "\n")] = '\0';
    for(int i = 0; i < 10; i++){
        T[0].Thu[i] = buffer[i] - '0';
    }
    fgets(buffer,sizeof(buffer),tableFile);
    buffer[strcspn(buffer, "\n")] = '\0';
    for(int i = 0; i < 10; i++){
        T[0].Fri[i] = buffer[i] - '0';
    }
    fgets(buffer,sizeof(buffer),tableFile);
    buffer[strcspn(buffer, "\n")] = '\0';
    for(int i = 0; i < 10; i++){
        T[0].Sat[i] = buffer[i] - '0';
    }
    fclose(tableFile);
}

void display_timetable(struct Timetable T[]){
    char x[2][10] = {"Free","Booked"};
    printf("\n=================================================== VEHICLE SERVICE TIMETABLE  ===================================================\n\n");
    printf("(Monday)   ");                                  //display the full time table
    for(int i = 0; i < 10; i++){
        printf("%02d - %-6s|",8 + i,x[T[0].Mon[i]]);
    }
    printf("\n(Tuesday)  ");
    for(int i = 0; i < 10; i++){
        printf("%02d - %-6s|",8 + i,x[T[0].Tue[i]]);
    }
    printf("\n(Wensday)  ");
    for(int i = 0; i < 10; i++){
        printf("%02d - %-6s|",8 + i,x[T[0].Wed[i]]);
    }
    printf("\n(Thusday)  ");
    for(int i = 0; i < 10; i++){
        printf("%02d - %-6s|",8 + i,x[T[0].Thu[i]]);
    }
    printf("\n(Friday)   ");
    for(int i = 0; i < 10; i++){
        printf("%02d - %-6s|",8 + i,x[T[0].Fri[i]]);
    }
    printf("\n(Saturday) ");
    for(int i = 0; i < 10; i++){
        printf("%02d - %-6s|",8 + i,x[T[0].Sat[i]]);
    }
    printf("\n");
    printf("\n==================================================================================================================================\n");
}

int ServicesPackges(){
    int mode;
    char buy;
    char packageInfo[3][300] = {                            //displaying the pacakges available
        "\nEngine oil change\n"
        "Oil filter replacement\n"
        "Tire pressure check\n"
        "Brake inspection\n"
        "Battery check\n"
        "Fluid top-up (coolant, washer fluid, brake fluid)\n"
        "General vehicle inspection",

        "\nEngine diagnostics\n"
        "Brake repair/service\n"
        "Suspension inspection\n"
        "Wheel alignment\n"
        "AC inspection and servicing\n"
        "Transmission check\n"
        "Minor mechanical repairs",

        "\nEverything in Basic + Performance packages\n"
        "Full vehicle scan & diagnostics\n"
        "Interior cleaning & vacuum\n"
        "Exterior wash & polish\n"
        "Paint protection\n"
        "Pickup & delivery option\n"
        "Service history update & reminder setup"};
    printf("\n1. Basic Maintenance Package - Rs. 8,000");
    printf("\n2. Performance & Repair Package - Rs. 20,000");
    printf("\n3. Premium Full Care Package - Rs. 50,000");
    printf("\n4. Exit\n\nChoose Package :  ");
    while(true){
        mode = Integr_check();                                  //choosing package
        switch(mode){
            case 1:
                printf("\n===== Basic Maintenance Package - Rs. 8,000 =====\n");
                printf("%s",packageInfo[0]);
                printf("\n=================================================\n");
                break;
            case 2:
                printf("\n===== Performance & Repair Package - Rs. 20,000 =====\n");
                printf("%s",packageInfo[1]);
                printf("\n====================================================\n");
                break;
            case 3:
                printf("\n===== Premium Full Care Package - Rs. 50,000 =====\n");
                printf("%s",packageInfo[2]);
                printf("\n==================================================\n");
                break;
            case 4:
                return 0;
            default:
                printf("Invalid Input try again :  ");
                continue;
        }
        printf("\n\nPurchase this package ? (Y/N) :  ");            //purchasing process
        scanf(" %c",&buy);
        if(buy == 'Y' || buy == 'y'){
            if(mode == 1){
                return 8000;
            }else if(mode == 2){
                return 20000;
            }else{
                return 50000;
            }
        }else{
            return 0;
        }
        break;
    }
    return 0;
}

void change_timetable(struct Timetable T[],int Bill,char Info[30],struct Appoinment A[],int A_no){
    int x,y;
    printf("\nAvailable Times :\n\n");
    display_timetable(T);
    printf("\n\n1. Mon / 2. Tue / 3. Wed / 4. Thu / 5. Fri / 6. Sat / 7. Exit\nSelect date :  ");
    while(true){
        x = Integr_check();
        if(x > 0 && x < 8 && x != 7){
            break;                                          //Pick date for appoinment
        }else if(x == 7){
            return;
        }else{
            printf("Invalid input, Try again :  ");
            continue;
        }
    }
    printf("Select time ( 8 - 17 ) :  ");                   //pick time
    while(true){
        y = Integr_check();
        if(y > 7 && y < 18){
            break;
        }else{
            printf("Invalid input, Try again :  ");
            continue;
        }
    }
    y = y - 8;
    if(x == 1){
        T[0].Mon[y] = 1;
    }else if(x == 2){
        T[0].Tue[y] = 1;
    }else if(x == 3){
        T[0].Wed[y] = 1;                    //updating the struct with choosen date and time
    }else if(x == 4){
        T[0].Thu[y] = 1;
    }else if(x == 5){
        T[0].Fri[y] = 1;
    }else if(x == 6){
        T[0].Sat[y] = 1;
    }
    FILE *Tfile = fopen("System\\TimeTable.txt","w");
    for(int i = 0; i < 10; i++){                                //updating file with new timetbale
        fprintf(Tfile,"%d",T[0].Mon[i]);
    }
    fprintf(Tfile,"\n");
    for(int i = 0; i < 10; i++){
        fprintf(Tfile,"%d",T[0].Tue[i]);
    }
    fprintf(Tfile,"\n");
    for(int i = 0; i < 10; i++){
        fprintf(Tfile,"%d",T[0].Wed[i]);
    }
    fprintf(Tfile,"\n");
    for(int i = 0; i < 10; i++){
        fprintf(Tfile,"%d",T[0].Thu[i]);
    }
    fprintf(Tfile,"\n");
    for(int i = 0; i < 10; i++){
        fprintf(Tfile,"%d",T[0].Fri[i]);
    }
    fprintf(Tfile,"\n");
    for(int i = 0; i < 10; i++){
        fprintf(Tfile,"%d",T[0].Sat[i]);
    }
    fprintf(Tfile,"\n");
    fclose(Tfile);
    Report_generation(Bill,Info,x,y,A,A_no);
}

void Report_generation(int Bill,char Info[30],int day,int time,struct Appoinment A[],int A_no){
    char detail[70];
    char week[7][20] = {"Mon","Tue","Wed","Thu","Fri","Sat"};
    sprintf(detail, "%s - %d - Date: %s Time: %d:00",Info, Bill, week[day - 1], time + 8);              //combining bill and appointment data
    FILE *report1 = fopen("Booking\\Appointment.txt","a");
    fprintf(report1,"%s\n",detail);
    fclose(report1);
    FILE *report2 = fopen("Booking\\Dates.txt","a");
    fprintf(report2,"%d\n",day);
    fclose(report2);                                        //relevant files and struct updating
    FILE *report3 = fopen("Booking\\Time.txt","a");
    fprintf(report3,"%d\n",time);
    fclose(report3);
    strcpy(A[A_no].info,detail);
    A[A_no].date = day;
    A[A_no].time = time;
}

int Report_update(struct Appoinment A[]){
    char buffer[100] = {0};
    int n = 0;
    FILE *x1 = fopen("Booking\\Appointment.txt","r");               //getting previous appointment data
    while(fgets(buffer,sizeof(buffer),x1) != NULL){                             
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(A[n].info,buffer);
        n++;
    }
    fclose(x1);
    FILE *x2 = fopen("Booking\\Dates.txt","r");
    for(int i = 0; i < n; i++){
        fgets(buffer,sizeof(buffer),x2);
        buffer[strcspn(buffer, "\n")] = '\0';
        A[i].date = atoi(buffer);
    }
    fclose(x2);
    FILE *x3 = fopen("Booking\\Time.txt","r");
    for(int i = 0; i < n; i++){
        fgets(buffer,sizeof(buffer),x3);
        buffer[strcspn(buffer, "\n")] = '\0';
        A[i].date = atoi(buffer);
    }
    fclose(x3);
    return n;
}

void buy_parts(struct SparePart S[],float *B){
    int choice,Quantity,K = 0;
    float sum = 0.0;        
    display_inventory(S);
    while(true){
        printf("\nItem Number (0 - Done) :  ");     //choosing the spare part
        choice = Integr_check();
        if(choice == 0){ 
            if(K == 0){
                return;
            }else{
                break;
            }
        }else if(choice > 0 && choice < 11){
            while(true){
                printf("Quantity :  ");                 //choosing the quanitity
                Quantity = Integr_check();
                if(Quantity != 0 && Quantity <= S[choice - 1].quantity){
                    sum = sum + Quantity * S[choice - 1].price;                     //calculating sum, updating struct and file
                    S[choice - 1].quantity -= Quantity;
                    FILE *W1 = fopen("Inventory\\quantity.txt","w");
                    for(int i = 0; i < 10 ; i++){
                        fprintf(W1,"%d\n",S[i].quantity);
                    }
                    fclose(W1);
                }else{
                    printf("Invalid input, Try again :  ");
                    continue;
                }
                break;
            }
        }else{
            printf("Invalid input, Try again :  ");
            continue;
        }
        printf("\n%s - %d X %.2f = %.2f\n",S[choice - 1].part,Quantity,S[choice - 1].price,Quantity*S[choice - 1].price);
        K++;
    }
    printf("\nTotal is %.2f\n",sum);            //display total
    bool y = payments(B,sum);                   //paying process
}

void Appoinment_history(struct Appoinment A[],int n){
    printf("\n");
    for(int i = 0; i < n; i++){
        printf("%s\n",A[i].info);           //display all appoinments
    }
}