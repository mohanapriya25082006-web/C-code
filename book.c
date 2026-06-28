#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char name[50];
    char author[50];
    float price;
};

void addBook();
void showBooks();
void searchBook();
void deleteBook();

int main() {
    int choice;

    while (1) {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Delete Book\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addBook();
                break;

            case 2:
                showBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                deleteBook();
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid Choice\n");
        }
    }

    return 0;
}


void addBook() {
    FILE *fp;
    struct Book b;

    fp = fopen("library.dat","ab");

    if(fp == NULL) {
        printf("File Error\n");
        return;
    }

    printf("Enter Book ID: ");
    scanf("%d",&b.id);

    printf("Enter Book Name: ");
    scanf(" %[^\n]",b.name);

    printf("Enter Author Name: ");
    scanf(" %[^\n]",b.author);

    printf("Enter Price: ");
    scanf("%f",&b.price);


    fwrite(&b,sizeof(b),1,fp);

    fclose(fp);

    printf("Book Added Successfully\n");
}


void showBooks() {

    FILE *fp;
    struct Book b;

    fp=fopen("library.dat","rb");

    if(fp==NULL) {
        printf("No Books Available\n");
        return;
    }


    printf("\nID\tName\t\tAuthor\t\tPrice\n");
    printf("---------------------------------------------\n");


    while(fread(&b,sizeof(b),1,fp)) {

        printf("%d\t%-15s\t%-15s\t%.2f\n",
        b.id,b.name,b.author,b.price);

    }


    fclose(fp);
}


void searchBook() {

    FILE *fp;
    struct Book b;
    int id,found=0;

    fp=fopen("library.dat","rb");


    printf("Enter Book ID: ");
    scanf("%d",&id);


    while(fread(&b,sizeof(b),1,fp)) {

        if(b.id==id) {

            printf("\nBook Found\n");
            printf("ID: %d\n",b.id);
            printf("Name: %s\n",b.name);
            printf("Author: %s\n",b.author);
            printf("Price: %.2f\n",b.price);

            found=1;
            break;
        }
    }


    if(found==0)
        printf("Book Not Found\n");


    fclose(fp);
}


void deleteBook() {

    FILE *fp,*temp;
    struct Book b;
    int id,found=0;


    fp=fopen("library.dat","rb");
    temp=fopen("temp.dat","wb");


    printf("Enter Book ID to Delete: ");
    scanf("%d",&id);



    while(fread(&b,sizeof(b),1,fp)) {

        if(b.id!=id) {

            fwrite(&b,sizeof(b),1,temp);

        }
        else {
            found=1;
        }
    }


    fclose(fp);
    fclose(temp);


    remove("library.dat");
    rename("temp.dat","library.dat");


    if(found)
        printf("Book Deleted Successfully\n");
    else
        printf("Book Not Found\n");
}