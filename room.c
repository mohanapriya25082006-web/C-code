#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Room {
    int roomNo;
    char customer[50];
    int days;
    float bill;
};

void bookRoom();
void displayRooms();
void searchRoom();
void checkout();

int main() {

    int choice;

    while(1) {

        printf("\n===== HOTEL MANAGEMENT SYSTEM =====\n");
        printf("1. Book Room\n");
        printf("2. Display Rooms\n");
        printf("3. Search Room\n");
        printf("4. Checkout\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d",&choice);


        switch(choice) {

            case 1:
                bookRoom();
                break;

            case 2:
                displayRooms();
                break;

            case 3:
                searchRoom();
                break;

            case 4:
                checkout();
                break;

            case 5:
                exit(0);

            default:
                printf("Wrong Choice\n");
        }
    }

    return 0;
}


void bookRoom() {

    FILE *fp;
    struct Room r;


    fp=fopen("hotel.dat","ab");


    printf("Enter Room Number: ");
    scanf("%d",&r.roomNo);


    printf("Enter Customer Name: ");
    scanf(" %[^\n]",r.customer);


    printf("Enter Number of Days: ");
    scanf("%d",&r.days);


    r.bill=r.days*1000;


    fwrite(&r,sizeof(r),1,fp);


    fclose(fp);


    printf("Room Booked Successfully\n");
}



void displayRooms() {

    FILE *fp;
    struct Room r;


    fp=fopen("hotel.dat","rb");


    if(fp==NULL) {
        printf("No Records\n");
        return;
    }


    printf("\nRoom\tCustomer\tDays\tBill\n");
    printf("--------------------------------\n");


    while(fread(&r,sizeof(r),1,fp)) {

        printf("%d\t%-15s\t%d\t%.2f\n",
        r.roomNo,r.customer,r.days,r.bill);

    }


    fclose(fp);
}



void searchRoom() {

    FILE *fp;
    struct Room r;
    int no,found=0;


    fp=fopen("hotel.dat","rb");


    printf("Enter Room Number: ");
    scanf("%d",&no);



    while(fread(&r,sizeof(r),1,fp)) {


        if(r.roomNo==no) {

            printf("\nRoom Found\n");
            printf("Customer: %s\n",r.customer);
            printf("Days: %d\n",r.days);
            printf("Bill: %.2f\n",r.bill);

            found=1;
            break;
        }

    }


    if(found==0)
        printf("Room Not Found\n");


    fclose(fp);
}



void checkout() {

    FILE *fp,*temp;
    struct Room r;
    int no,found=0;


    fp=fopen("hotel.dat","rb");
    temp=fopen("temp.dat","wb");


    printf("Enter Room Number for Checkout: ");
    scanf("%d",&no);



    while(fread(&r,sizeof(r),1,fp)) {


        if(r.roomNo!=no) {

            fwrite(&r,sizeof(r),1,temp);

        }
        else {

            found=1;
            printf("Checkout Completed\n");
            printf("Final Bill: %.2f\n",r.bill);
        }

    }


    fclose(fp);
    fclose(temp);


    remove("hotel.dat");
    rename("temp.dat","hotel.dat");


    if(found==0)
        printf("Room Not Found\n");
}