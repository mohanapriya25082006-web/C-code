#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Employee
{
    int id;
    char name[50];
    float salary;
    float bonus;
    float netSalary;
};

void addEmployee();
void displayEmployee();
void searchEmployee();
void deleteEmployee();

int main()
{
    int choice;

    while(1)
    {
        printf("\n===== EMPLOYEE PAYROLL SYSTEM =====\n");
        printf("1. Add Employee\n");
        printf("2. Display Employees\n");
        printf("3. Search Employee\n");
        printf("4. Delete Employee\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                addEmployee();
                break;

            case 2:
                displayEmployee();
                break;

            case 3:
                searchEmployee();
                break;

            case 4:
                deleteEmployee();
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid Choice\n");
        }
    }

    return 0;
}


void addEmployee()
{
    FILE *fp;
    struct Employee e;

    fp=fopen("employee.dat","ab");


    printf("Enter Employee ID: ");
    scanf("%d",&e.id);

    printf("Enter Name: ");
    scanf(" %[^\n]",e.name);

    printf("Enter Salary: ");
    scanf("%f",&e.salary);


    e.bonus=e.salary*0.10;
    e.netSalary=e.salary+e.bonus;


    fwrite(&e,sizeof(e),1,fp);

    fclose(fp);

    printf("Employee Added Successfully\n");
}



void displayEmployee()
{
    FILE *fp;
    struct Employee e;


    fp=fopen("employee.dat","rb");


    if(fp==NULL)
    {
        printf("No Data Found\n");
        return;
    }


    printf("\nID\tName\t\tSalary\tNet Salary\n");
    printf("--------------------------------------\n");


    while(fread(&e,sizeof(e),1,fp))
    {
        printf("%d\t%-15s\t%.2f\t%.2f\n",
        e.id,e.name,e.salary,e.netSalary);
    }


    fclose(fp);
}



void searchEmployee()
{
    FILE *fp;
    struct Employee e;
    int id,found=0;


    fp=fopen("employee.dat","rb");


    printf("Enter Employee ID: ");
    scanf("%d",&id);



    while(fread(&e,sizeof(e),1,fp))
    {
        if(e.id==id)
        {
            printf("\nEmployee Found\n");
            printf("ID: %d\n",e.id);
            printf("Name: %s\n",e.name);
            printf("Salary: %.2f\n",e.salary);
            printf("Bonus: %.2f\n",e.bonus);
            printf("Net Salary: %.2f\n",e.netSalary);

            found=1;
            break;
        }
    }


    if(found==0)
        printf("Employee Not Found\n");


    fclose(fp);
}



void deleteEmployee()
{
    FILE *fp,*temp;
    struct Employee e;
    int id,found=0;


    fp=fopen("employee.dat","rb");
    temp=fopen("temp.dat","wb");


    printf("Enter Employee ID to Delete: ");
    scanf("%d",&id);



    while(fread(&e,sizeof(e),1,fp))
    {
        if(e.id!=id)
        {
            fwrite(&e,sizeof(e),1,temp);
        }
        else
        {
            found=1;
        }
    }


    fclose(fp);
    fclose(temp);


    remove("employee.dat");
    rename("temp.dat","employee.dat");


    if(found)
        printf("Employee Deleted\n");
    else
        printf("Employee Not Found\n");
}