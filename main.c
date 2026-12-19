#include <stdio.h>
#include <string.h>

struct Donor
{
    char name[50];
    int age;
    char bloodGroup[5];
    char city[30];
    char contact[15];
    int available;
};

void registerDonor(struct Donor *donor)
{
    printf("\n--- Donor Registration ---\n");

    printf("Enter donor name: ");
    scanf(" %49[^\n]", donor->name);

    printf("Enter donor age: ");
    scanf("%d", &donor->age);

    printf("Enter blood group (e.g. A+, B+, O-): ");
    scanf("%4s", donor->bloodGroup);

    printf("Enter donor city: ");
    scanf(" %29[^\n]", donor->city);

    printf("Enter contact number: ");
    scanf("%14s", donor->contact);

    FILE *file = fopen("donors.txt", "a");
    if(file == NULL)
    {
        printf("Error opening donor file!\n");
        return;
    }

    donor->available = 1;

    fprintf(file, "%s, %d, %s, %s, %s, %d\n",
        donor->name,
        donor->age,
        donor->bloodGroup,
        donor->city,
        donor->contact,
        donor->available);

    fclose(file);

    printf("\nDonor registered successfully!\n");
}

int loadDonors(struct Donor donor[], int maxDonors){
    FILE *file;
    file = fopen("donors.txt", "r");
    if(file == NULL){
        return 0;
    }
    int count = 0;
    char line[150];

    while(count < maxDonors && fgets(line, sizeof(line), file) != NULL)
    {
        int result = sscanf(line, " %49[^,], %d, %4[^,], %29[^,], %14[^,], %d",
            donor[count].name,
                &donor[count].age,
                donor[count].bloodGroup,
                donor[count].city,
                donor[count].contact,
                &donor[count].available);

        if(result == 5)
        {
            donor[count].available = 1;
        }

        if(result == 5 || result == 6)
        {
            count++;
        }
    }

    fclose(file);
    return count;
}

void saveDonors(struct Donor donor[], int donorCount)
{
    FILE *file = fopen("donors.txt", "w");

    if(file == NULL)
    {
        printf("Error saving donor records!\n");
        return;
    }

    for(int i = 0; i < donorCount; i++)
    {
        fprintf(file, "%s, %d, %s, %s, %s, %d\n",
            donor[i].name,
            donor[i].age,
            donor[i].bloodGroup,
            donor[i].city,
            donor[i].contact,
            donor[i].available);
    }
    fclose(file);
}

void searchByBloodGroup(struct Donor donor[], int donorCount){
    char bloodGroup[5];
    int found = 0;

    printf("\n--- Search Donors by Blood Group ---\n");
    printf("Enter blood group to search: ");
    scanf("%4s", bloodGroup);

    for(int i = 0; i < donorCount; i++)
    {
        if(strcmp(donor[i].bloodGroup, bloodGroup) == 0)
        {
            printf("\nDonor Found!\n");
            printf("Name: %s\n", donor[i].name);
            printf("Age: %d\n", donor[i].age);
            printf("Blood Group: %s\n", donor[i].bloodGroup);
            printf("City: %s\n", donor[i].city);
            printf("Contact: %s\n", donor[i].contact);
            printf("Availability: %s\n", donor[i].available ? "Available" : "Not Available");

            found = 1;
        }
    }
    if(found == 0)
    {
        printf("\nNo donors found for this blood group.\n");
    }
}

void searchByLocation(struct Donor donor[], int donorCount)
{
    char city[30];
    int found = 0;

    printf("\n--- Search Donors by Location ---\n");
    printf("Enter city to search: ");
    scanf(" %29[^\n]", city);

    for(int i = 0; i < donorCount; i++)
    {
        if(strcmp(donor[i].city, city) == 0)
        {
            printf("\nDonor Found!\n");
            printf("Name: %s\n", donor[i].name);
            printf("Age: %d\n", donor[i].age);
            printf("Blood Group: %s\n", donor[i].bloodGroup);
            printf("City: %s\n", donor[i].city);
            printf("Contact: %s\n", donor[i].contact);
            printf("Availability: %s\n", donor[i].available ? "Available" : "Not Available");

            found = 1;
        }
    }
    if(found == 0)
    {
        printf("\nNo Donors found for this location.\n");
    }
}

void updateAvailability(struct Donor donor[], int donorCount)
{
    char contact[15];
    int found = 0;
    int status;

    printf("\n--- Update Donor Availability ---\n");
    printf("Enter your registered contact number: ");
    scanf("%14s", contact);

    for(int i = 0; i < donorCount; i++)
    {
        if(strcmp(donor[i].contact, contact) == 0)
        {
            printf("\nDonor Found!\n");
            printf("1. Available\n");
            printf("0. Not Available\n");
            printf("Enter new availability status: ");
            scanf("%d", &status);

            if(status == 0 || status == 1)
            {
                donor[i].available = status;
                saveDonors(donor, donorCount);

                printf("\nAvailability updated successfully!\n");
            } else {
                printf("\nInvalid status! Enter 1 or 0.\n");
            }

            found = 1;
        }
    }
    
    if(found == 0)
    {
        printf("\nDonor not found!\n");
    }
}

void submitBloodRequest()
{
    char patientName[50];
    char bloodGroup[5];
    char city[30];
    char contact[15];

    printf("\n--- Submit Blood Request ---\n");
    
    printf("Enter patient name: ");
    scanf(" %49[^\n]", patientName);

    printf("Enter required blood group: ");
    scanf("%4s", bloodGroup);

    printf("Enter city: ");
    scanf(" %29[^\n]", city);

    printf("Enter contact number: ");
    scanf("%14s", contact);

    FILE *file = fopen("requests.txt", "a");

    if(file == NULL)
    {
        printf("Error opening request file!\n");
        return;
    }

    fprintf(file, "%s, %s, %s, %s\n",
        patientName,
        bloodGroup,
        city,
        contact);

    fclose(file);

    printf("\nBlood request submitted successfully!\n");
}

void viewBloodRequests()
{
    char patientName[50];
    char bloodGroup[5];
    char city[30];
    char contact[15];

    FILE *file = fopen("requests.txt", "r");

    if(file == NULL)
    {
        printf("\nNo blood requests found!\n");
        return;
    }

    printf("\n--- Blood Requests ---\n");

    while(fscanf(file, " %49[^,], %4[^,], %29[^,], %14[^\n]",
        patientName,
        bloodGroup,
        city,
        contact) == 4)
    {
        printf("\nPatient Name: %s\n", patientName);
        printf("Blood Group: %s\n", bloodGroup);
        printf("City: %s\n", city);
        printf("Contact: %s\n", contact);
        printf("------------------------------\n");
    }

    fclose(file);
}

int main()
{
    int choice;

    struct Donor donor[100];
    int donorCount = 0;
    donorCount = loadDonors(donor, 100);

    FILE *file;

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
    printf("6. View Blood Requests\n");
    printf("0. Exit\n");

    printf("\nEnter your choice: ");
    if(scanf("%d", &choice) != 1){
        printf("\nInvalid input! Please enter a number.\n");
        while(getchar() != '\n');
        continue;
    }

    switch(choice)
    {
        case 1:
            if(donorCount < 100){
            registerDonor(&donor[donorCount]);
            donorCount++;
            } else{
                printf("\nDonor storage is full.\n");
            }
            break;

        case 2:
            searchByBloodGroup(donor, donorCount);
            break;

        case 3:
            searchByLocation(donor, donorCount);
            break;

        case 4:
            submitBloodRequest();
            break;

        case 5:
            updateAvailability(donor, donorCount);
            break;

        case 6:
            viewBloodRequests();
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