#include <stdio.h>
int main()
{
    int choice;

    do
    {
    printf("====================================\n");
    printf("            BLOOD BRIDGE\n");
    printf("      Blood Donor Finder System\n");
    printf("====================================\n");

    printf("\n1. Register as a Donor\n");
    printf("2. Search Donors by Blood Group\n");
    printf("3. Search Donors by Location\n");
    printf("4. Submit Blood Request\n");
    printf("5. Update Donor Availability\n");
    printf("0. Exit\n");

    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1:
            printf("Donor Registration Selected.\n");
            break;

        case 2:
            printf("Blood Group Search Selected\n");
            break;

        case 3:
            printf("Location Search Selected.\n");
            break;

        case 4:
            printf("Blood Request Selected.\n");
            break;

        case 5:
            printf("Update Donor Availability Selected.\n");
            break;

        case 0:
            printf("Thank you for using Blood-Bridge!\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
    }
    
    } while(choice != 0);


    return 0;
}