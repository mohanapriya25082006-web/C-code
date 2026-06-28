#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product {
    int id;
    char name[50];
    int qty;
    float price;
};

void addProduct();
void displayProducts();
void bill();

int main()
{
    int choice;

    while(1)
    {
        printf("\n===== SHOPPING BILLING SYSTEM =====\n");
        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Generate Bill\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                addProduct();
                break;

            case 2:
                displayProducts();
                break;

            case 3:
                bill();
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}


void addProduct()
{
    FILE *fp;
    struct Product p;

    fp=fopen("product.dat","ab");

    printf("Enter Product ID: ");
    scanf("%d",&p.id);

    printf("Enter Product Name: ");
    scanf(" %[^\n]",p.name);

    printf("Enter Quantity: ");
    scanf("%d",&p.qty);

    printf("Enter Price: ");
    scanf("%f",&p.price);

    fwrite(&p,sizeof(p),1,fp);

    fclose(fp);

    printf("Product Added Successfully\n");
}


void displayProducts()
{
    FILE *fp;
    struct Product p;

    fp=fopen("product.dat","rb");

    if(fp==NULL)
    {
        printf("No Products Found\n");
        return;
    }

    printf("\nID\tName\t\tQty\tPrice\n");
    printf("-----------------------------------\n");

    while(fread(&p,sizeof(p),1,fp))
    {
        printf("%d\t%-15s\t%d\t%.2f\n",
        p.id,p.name,p.qty,p.price);
    }

    fclose(fp);
}


void bill()
{
    FILE *fp;
    struct Product p;

    int id,qty;
    float total=0;
    char ch='y';


    fp=fopen("product.dat","rb");


    while(ch=='y'||ch=='Y')
    {
        printf("\nEnter Product ID: ");
        scanf("%d",&id);

        printf("Enter Quantity: ");
        scanf("%d",&qty);


        rewind(fp);

        while(fread(&p,sizeof(p),1,fp))
        {
            if(p.id==id)
            {
                printf("\n%s x %d = %.2f\n",
                p.name,qty,p.price*qty);

                total += p.price*qty;
                break;
            }
        }


        printf("Add more items? (y/n): ");
        scanf(" %c",&ch);
    }


    printf("\n====================\n");
    printf("TOTAL BILL = %.2f\n",total);
    printf("====================\n");


    fclose(fp);
}