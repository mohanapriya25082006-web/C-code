#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account
{
    int accNo;
    char name[50];
    int pin;
    float balance;
};

void create();
void login();
void showMenu(struct Account a);

int main()
{
    int choice;

    while(1)
    {
        printf("\n===== ADVANCED BANK SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Login\n");
        printf("3. Exit\n");

        printf("Enter choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                create();
                break;

            case 2:
                login();
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}


void create()
{
    FILE *fp;
    struct Account a;

    fp=fopen("account.dat","ab");


    printf("Account Number: ");
    scanf("%d",&a.accNo);

    printf("Name: ");
    scanf(" %[^\n]",a.name);

    printf("Create PIN: ");
    scanf("%d",&a.pin);

    printf("Initial Balance: ");
    scanf("%f",&a.balance);


    fwrite(&a,sizeof(a),1,fp);

    fclose(fp);

    printf("Account Created\n");
}



void login()
{
    FILE *fp;
    struct Account a;

    int acc,pin,found=0;


    fp=fopen("account.dat","rb+");


    printf("Account Number: ");
    scanf("%d",&acc);

    printf("PIN: ");
    scanf("%d",&pin);



    while(fread(&a,sizeof(a),1,fp))
    {
        if(a.accNo==acc && a.pin==pin)
        {
            found=1;
            showMenu(a);
            break;
        }
    }


    if(!found)
        printf("Wrong Account or PIN\n");


    fclose(fp);
}



void showMenu(struct Account a)
{
    FILE *fp;
    struct Account temp;

    int ch;
    float amount;


    while(1)
    {
        printf("\n===== ACCOUNT MENU =====\n");
        printf("1. Balance\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Logout\n");

        printf("Choice: ");
        scanf("%d",&ch);


        switch(ch)
        {
            case 1:
                printf("Balance = %.2f\n",a.balance);
                break;


            case 2:
                printf("Deposit amount: ");
                scanf("%f",&amount);

                a.balance += amount;

                fp=fopen("account.dat","rb+");

                while(fread(&temp,sizeof(temp),1,fp))
                {
                    if(temp.accNo==a.accNo)
                    {
                        fseek(fp,-sizeof(temp),SEEK_CUR);
                        fwrite(&a,sizeof(a),1,fp);
                        break;
                    }
                }

                fclose(fp);

                printf("Deposit successful\n");
                break;



            case 3:
                printf("Withdraw amount: ");
                scanf("%f",&amount);


                if(amount<=a.balance)
                {
                    a.balance -= amount;

                    fp=fopen("account.dat","rb+");

                    while(fread(&temp,sizeof(temp),1,fp))
                    {
                        if(temp.accNo==a.accNo)
                        {
                            fseek(fp,-sizeof(temp),SEEK_CUR);
                            fwrite(&a,sizeof(a),1,fp);
                            break;
                        }
                    }

                    fclose(fp);

                    printf("Collect cash\n");
                }
                else
                    printf("Insufficient balance\n");

                break;


            case 4:
                return;


            default:
                printf("Invalid\n");
        }
    }
}