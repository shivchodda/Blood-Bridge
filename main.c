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

int registerDonor(struct Donor *donor, struct Donor existingDonors[], int donorCount)
{
    printf("\n--- Donor Registration ---\n");

    printf("Enter donor name: ");
    scanf(" %49[^\n]", donor->name);

    int validAge;

    do
    {
        printf("Enter donor age: ");

        if(scanf("%d", &donor->age) != 1)
        {
            printf("Invalid input! Please enter a number.\n");

            while(getchar() != '\n');

            validAge = 0;
        }
            else if(donor->age < 18 || donor->age >= 60)
        {
            printf("Donor must be between 18 and 59 years old!\n");
            validAge = 0;
        }
        else
        {
                validAge = 1;
    }

    } while(validAge == 0);

    int valid = 0;

    while(valid == 0)
    {
        printf("Enter blood group (e.g. A+, B+, O-): ");
        scanf("%4s", donor->bloodGroup);

        if(strcmp(donor->bloodGroup, "A+") == 0 ||
           strcmp(donor->bloodGroup, "A-") == 0 ||
           strcmp(donor->bloodGroup, "B+") == 0 ||
           strcmp(donor->bloodGroup, "B-") == 0 ||
           strcmp(donor->bloodGroup, "AB+") == 0 ||
           strcmp(donor->bloodGroup, "AB-") == 0 ||
           strcmp(donor->bloodGroup, "O+") == 0 ||
           strcmp(donor->bloodGroup, "O-") == 0)
        {
            valid = 1;
        } else {
            printf("Invalid Blood group!\n");
        }
    }

    printf("Enter donor city: ");
    scanf(" %29[^\n]", donor->city);

    int validContact = 0;

while(validContact == 0)
{
    printf("Enter contact number: ");
    scanf("%14s", donor->contact);

    validContact = 1;

    for(int i = 0; donor->contact[i] != '\0'; i++)
    {
        if(donor->contact[i] < '0' || donor->contact[i] > '9')
        {
            validContact = 0;
            break;
        }
    }

    if(validContact == 0)
    {
        printf("Invalid contact number! Enter digits only.\n");
    }
}

    for(int i = 0; i < donorCount; i++)
    {
        if(strcmp(donor->name, existingDonors[i].name) == 0 &&
                 donor->age == existingDonors[i].age &&
            strcmp(donor->bloodGroup, existingDonors[i].bloodGroup) == 0 &&
            strcmp(donor->city, existingDonors[i].city) == 0 &&
            strcmp(donor->contact, existingDonors[i].contact) == 0)
    {
        printf("\nThis donor is already registered!\n");
        return 0;
    }
    }

    FILE *file = fopen("donors.txt", "a");
    if(file == NULL)
    {
        printf("Error opening donor file!\n");
        return 0;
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

    return 1;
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
    int valid = 0;

    while(valid == 0)
    {
        printf("Enter blood group to search: ");
        scanf("%4s", bloodGroup);

        if(strcmp(bloodGroup, "A+") == 0 ||
            strcmp(bloodGroup, "A-") == 0 ||
            strcmp(bloodGroup, "B+") == 0 ||
            strcmp(bloodGroup, "B-") == 0 ||
            strcmp(bloodGroup, "AB+") == 0 ||
            strcmp(bloodGroup, "AB-") == 0 ||
            strcmp(bloodGroup, "O+") == 0 ||
            strcmp(bloodGroup, "O-") == 0)
        {
            valid = 1;
        }
            else
        {
            printf("Invalid blood group! Please try again.\n");
        }
    }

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

    int validContact = 1;

    for(int i = 0; contact[i] != '\0'; i++)
    {
        if(contact[i] < '0' || contact[i] > '9')
        {
            validContact = 0;
            break;
        }
    }

    if(validContact == 0)
    {
        printf("\nContact number must contain digits only!\n");
        return;
    }

    for(int i = 0; i < donorCount; i++)
    {
        if(strcmp(donor[i].contact, contact) == 0)
        {
            printf("\nDonor Found!\n");
            printf("1. Available\n");
            printf("0. Not Available\n");
            printf("Enter new availability status: ");
            if(scanf("%d", &status) != 1)
            {
                printf("\nInvalid input! Enter 1 or 0.\n");
                return;
            }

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

int submitBloodRequest()
{
    char patientName[50];
    char bloodGroup[5];
    char city[30];
    char contact[15];

    printf("\n--- Submit Blood Request ---\n");
    
    printf("Enter patient name: ");
    scanf(" %49[^\n]", patientName);

    int valid = 0;

    while(valid == 0)
    {
        printf("Enter required blood group: ");
        scanf("%4s", bloodGroup);

        if(strcmp(bloodGroup, "A+") == 0 ||
           strcmp(bloodGroup, "A-") == 0 ||
           strcmp(bloodGroup, "B+") == 0 ||
           strcmp(bloodGroup, "B-") == 0 ||
           strcmp(bloodGroup, "AB+") == 0 ||
           strcmp(bloodGroup, "AB-") == 0 ||
           strcmp(bloodGroup, "O+") == 0 ||
           strcmp(bloodGroup, "O-") == 0)
        {
            valid = 1;
        } else {
            printf("Invalid Blood group!\n");
        }
    }


    printf("Enter city: ");
    scanf(" %29[^\n]", city);

    int validContact = 0;

while(validContact == 0)
{
    printf("Enter contact number: ");
    scanf("%14s", contact);

    validContact = 1;

    for(int i = 0; contact[i] != '\0'; i++)
    {
        if(contact[i] < '0' || contact[i] > '9')
        {
            validContact = 0;
            break;
        }
    }

    if(validContact == 0)
    {
        printf("Invalid contact number! Enter digits only.\n");
    }
}

    FILE *checkFile = fopen("requests.txt", "r");

if(checkFile != NULL)
{
    char existingName[50];
    char existingBloodGroup[5];
    char existingCity[30];
    char existingContact[15];

    while(fscanf(checkFile, " %49[^,], %4[^,], %29[^,], %14[^\n]",
        existingName,
        existingBloodGroup,
        existingCity,
        existingContact) == 4)
    {
        if(strcmp(patientName, existingName) == 0 &&
           strcmp(bloodGroup, existingBloodGroup) == 0 &&
           strcmp(city, existingCity) == 0 &&
           strcmp(contact, existingContact) == 0)
        {
            printf("\nThis blood request already exists!\n");
            fclose(checkFile);
            return 0;
        }
    }

    fclose(checkFile);
}

    FILE *file = fopen("requests.txt", "a");

    if(file == NULL)
    {
        printf("Error opening request file!\n");
        return 0;
    }

    fprintf(file, "%s, %s, %s, %s\n",
        patientName,
        bloodGroup,
        city,
        contact);

    fclose(file);

    printf("\nBlood request submitted successfully!\n");

    return 1;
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

    int found = 0;

    while(fscanf(file, " %49[^,], %4[^,], %29[^,], %14[^\n]",
        patientName,
        bloodGroup,
        city,
        contact) == 4)
    {
        found = 1;

        printf("\nPatient Name: %s\n", patientName);
        printf("Blood Group: %s\n", bloodGroup);
        printf("City: %s\n", city);
        printf("Contact: %s\n", contact);
        printf("------------------------------\n");
    }

    if(found == 0)
    {
        printf("\nNo blood requests found!\n");
    }
    fclose(file);
}

void cancelBloodRequest()
{
    char patientName[50];
    char bloodGroup[5];
    char city[30];
    char contact[15];

    printf("\n--- Cancel Blood Request ---\n");

    printf("Enter patient name: ");
    scanf(" %49[^\n]", patientName);

    int valid = 0;

    while(valid == 0)
    {
        printf("Enter blood group: ");
        scanf("%4s", bloodGroup);

        if(strcmp(bloodGroup, "A+") == 0 ||
            strcmp(bloodGroup, "A-") == 0 ||
            strcmp(bloodGroup, "B+") == 0 ||
            strcmp(bloodGroup, "B-") == 0 ||
            strcmp(bloodGroup, "AB+") == 0 ||
            strcmp(bloodGroup, "AB-") == 0 ||
            strcmp(bloodGroup, "O+") == 0 ||
            strcmp(bloodGroup, "O-") == 0)
        {
            valid = 1;
        } else {
            printf("Invalid blood group! Please try again.\n");
        }
    }

    printf("Enter city: ");
    scanf(" %29[^\n]", city);

    printf("Enter contact number: ");
    scanf("%14s", contact);

    int validContact = 1;

    for(int i = 0; contact[i] != '\0'; i++)
    {
        if(contact[i] < '0' || contact[i] > '9')
        {
            validContact = 0;
            break;
        }
    }

    if(validContact == 0)
    {
        printf("\nContact number must contain digits only!\n");
        return;
    }

    int confirm;

    printf("\nAre you sure you want to cancel this request?\n");
    printf("Enter 1 for Yes or 0 for No: ");
    if(scanf("%d", &confirm) != 1)
    {
        printf("\nInvalid input! Enter 1 or 0.\n");
        while(getchar() != '\n');
        return;
    }

    if(confirm != 1 && confirm != 0)
    {
        printf("\nInvalid choice!\n");
        return;
    }

    if(confirm == 0)
    {
        printf("\nCancellation stopped.\n");
        return;
    }

    FILE *file = fopen("requests.txt", "r");

    if(file == NULL)
    {
        printf("\nNo blood requests found!\n");
        return;
    }

    FILE *tempFile = fopen("tempRequests.txt", "w");

    if(tempFile == NULL)
    {
        printf("\nError creating temporary file!\n");
        fclose(file);
        return;
    }

    char existingName[50];
    char existingBloodGroup[5];
    char existingCity[30];
    char existingContact[15];

    int found = 0;

    while(fscanf(file, " %49[^,], %4[^,], %29[^,], %14[^\n]",
        existingName,
        existingBloodGroup,
        existingCity,
        existingContact) == 4)
    {
        if(strcmp(patientName, existingName) == 0 &&
            strcmp(bloodGroup, existingBloodGroup) == 0 &&
            strcmp(city, existingCity) == 0 &&
            strcmp(contact, existingContact) == 0)
        {
            found = 1;
        } else {
            fprintf(tempFile, "%s, %s, %s, %s\n",
            existingName,
            existingBloodGroup,
            existingCity,
            existingContact);
        }
    }

    fclose(file);
    fclose(tempFile);

    if(found == 1)
    {
        if(remove("requests.txt") == 0)
        {
            if(rename("tempRequests.txt", "requests.txt") == 0)
            {
                printf("\nBlood request cancelled successfully!\n");
            }
                else
            {
                printf("\nError updating request file!\n");
            }
        }
            else
        {
            printf("\nError removing old request file!\n");
        }
    }
        else
    {
        remove("tempRequests.txt");
        printf("\nBlood request not found!\n");
    }
}

int main()
{
    int choice = -1;

    struct Donor donor[100];
    int donorCount = 0;
    donorCount = loadDonors(donor, 100);

    do
    {
    printf("====================================\n");
    printf("            BLOOD BRIDGE\n");
    printf("      Blood Donor Finder System\n");
    printf("====================================\n");

    printf("\n1. Register as a Donor\n");
    printf("2. Search Donors by Blood Group\n");
    printf("3. Search Donors by Location\n");
    printf("4. Update Donor Availability\n");
    printf("5. Submit Blood Request\n");
    printf("6. View Blood Requests\n");
    printf("7. Cancel Blood Request\n");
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
            if(donorCount < 100)
    {
        int result = registerDonor(&donor[donorCount], donor, donorCount);

        if(result == 1)
        {
            donorCount++;
        }
    } else {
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
            updateAvailability(donor, donorCount);
            break;

        case 5:
            submitBloodRequest();
            break;

        case 6:
            viewBloodRequests();
            break;

        case 7:
            cancelBloodRequest();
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