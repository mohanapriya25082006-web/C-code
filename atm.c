#include <stdio.h>
#include <stdlib.h>

struct Account
{
    int pin;
    char name[50];
    float balance;
};

void createAccount();
void checkBalance();
void deposit();
void withdraw();

int main()
{
    int choice;

    while(1)
    {
        printf("\n===== ATM MANAGEMENT SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Check Balance\n");
        printf("3. Deposit Money\n");
        printf("4. Withdraw Money\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d",&choice);


        switch(choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                checkBalance();
                break;

            case 3:
                deposit();
                break;

            case 4:
                withdraw();
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid Choice\n");
        }
    }

    return 0;
}


void createAccount()
{
    FILE *fp;
    struct Account a;

    fp=fopen("atm.dat","wb");


    printf("Enter PIN: ");
    scanf("%d",&a.pin);


    printf("Enter Name: ");
    scanf(" %[^\n]",a.name);


    printf("Enter Initial Balance: ");
    scanf("%f",&a.balance);


    fwrite(&a,sizeof(a),1,fp);

    fclose(fp);


    printf("Account Created Successfully\n");
}



void checkBalance()
{
    FILE *fp;
    struct Account a;
    int pin,found=0;


    fp=fopen("atm.dat","rb");


    printf("Enter PIN: ");
    scanf("%d",&pin);



    while(fread(&a,sizeof(a),1,fp))
    {
        if(a.pin==pin)
        {
            printf("\nName: %s\n",a.name);
            printf("Balance: %.2f\n",a.balance);

            found=1;
            break;
        }
    }


    if(found==0)
        printf("Wrong PIN\n");


    fclose(fp);
}



void deposit()
{
    FILE *fp;
    struct Account a;

    int pin;
    float amount;


    fp=fopen("atm.dat","rb+");


    printf("Enter PIN: ");
    scanf("%d",&pin);



    while(fread(&a,sizeof(a),1,fp))
    {
        if(a.pin==pin)
        {
            printf("Enter Amount: ");
            scanf("%f",&amount);


            a.balance += amount;


            fseek(fp,-sizeof(a),SEEK_CUR);

            fwrite(&a,sizeof(a),1,fp);


            printf("Deposit Successful\n");
            break;
        }
    }


    fclose(fp);
}



void withdraw()
{
    FILE *fp;
    struct Account a;

    int pin;
    float amount;


    fp=fopen("atm.dat","rb+");


    printf("Enter PIN: ");
    scanf("%d",&pin);



    while(fread(&a,sizeof(a),1,fp))
    {
        if(a.pin==pin)
        {
            printf("Enter Amount: ");
            scanf("%f",&amount);


            if(amount<=a.balance)
            {
                a.balance -= amount;


                fseek(fp,-sizeof(a),SEEK_CUR);

                fwrite(&a,sizeof(a),1,fp);


                printf("Please Collect Cash\n");
            }
            else
            {
                printf("Insufficient Balance\n");
            }

            break;
        }
    }


    fclose(fp);
}