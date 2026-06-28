#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Passenger
{
    int ticketNo;
    char name[50];
    int age;
    char train[50];
};

void bookTicket();
void displayTicket();
void searchTicket();
void cancelTicket();

int main()
{
    int choice;

    while(1)
    {
        printf("\n===== RAILWAY RESERVATION SYSTEM =====\n");
        printf("1. Book Ticket\n");
        printf("2. Display Tickets\n");
        printf("3. Search Ticket\n");
        printf("4. Cancel Ticket\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d",&choice);


        switch(choice)
        {
            case 1:
                bookTicket();
                break;

            case 2:
                displayTicket();
                break;

            case 3:
                searchTicket();
                break;

            case 4:
                cancelTicket();
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid Choice\n");
        }
    }

    return 0;
}



void bookTicket()
{
    FILE *fp;
    struct Passenger p;


    fp=fopen("train.dat","ab");


    printf("Enter Ticket Number: ");
    scanf("%d",&p.ticketNo);


    printf("Enter Passenger Name: ");
    scanf(" %[^\n]",p.name);


    printf("Enter Age: ");
    scanf("%d",&p.age);


    printf("Enter Train Name: ");
    scanf(" %[^\n]",p.train);



    fwrite(&p,sizeof(p),1,fp);


    fclose(fp);


    printf("Ticket Booked Successfully\n");
}



void displayTicket()
{
    FILE *fp;
    struct Passenger p;


    fp=fopen("train.dat","rb");


    if(fp==NULL)
    {
        printf("No Tickets Found\n");
        return;
    }


    printf("\nTicket\tName\t\tAge\tTrain\n");
    printf("---------------------------------------\n");


    while(fread(&p,sizeof(p),1,fp))
    {
        printf("%d\t%-15s\t%d\t%s\n",
        p.ticketNo,p.name,p.age,p.train);
    }


    fclose(fp);
}



void searchTicket()
{
    FILE *fp;
    struct Passenger p;
    int no,found=0;


    fp=fopen("train.dat","rb");


    printf("Enter Ticket Number: ");
    scanf("%d",&no);



    while(fread(&p,sizeof(p),1,fp))
    {
        if(p.ticketNo==no)
        {
            printf("\nTicket Found\n");
            printf("Name : %s\n",p.name);
            printf("Age  : %d\n",p.age);
            printf("Train: %s\n",p.train);

            found=1;
            break;
        }
    }


    if(found==0)
        printf("Ticket Not Found\n");


    fclose(fp);
}



void cancelTicket()
{
    FILE *fp,*temp;
    struct Passenger p;
    int no,found=0;


    fp=fopen("train.dat","rb");
    temp=fopen("temp.dat","wb");


    printf("Enter Ticket Number: ");
    scanf("%d",&no);



    while(fread(&p,sizeof(p),1,fp))
    {
        if(p.ticketNo!=no)
        {
            fwrite(&p,sizeof(p),1,temp);
        }
        else
        {
            found=1;
        }
    }


    fclose(fp);
    fclose(temp);


    remove("train.dat");
    rename("temp.dat","train.dat");


    if(found)
        printf("Ticket Cancelled\n");
    else
        printf("Ticket Not Found\n");
}