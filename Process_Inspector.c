#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<string.h>

void GetSectionType(char *details, char *perm, char *section)
{
    if(strcmp(details,"[heap]") == 0)
    {
        strcpy(section,"HEAP");
    }
    else if(strcmp(details,"[stack]") == 0)
    {
        strcpy(section,"STACK");
    }
    else if(strcmp(details,"[vdso]") == 0)
    {
        strcpy(section,"VDSO");
    }
    else if(strcmp(details,"[vvar]") == 0)
    {
        strcpy(section,"VVAR");
    }
    else if(perm[2] == 'x')
    {
        strcpy(section,"TEXT");
    }
    else if(perm[1] == 'w')
    {
        strcpy(section,"DATA");
    }
    else 
    {
        strcpy(section,"OTHER");
    }
}

void ShowMemoryLayout(int PID)
{
    FILE * fp = NULL;
    char line[80];
    char fileName[100];

    sprintf(fileName,"/proc/%d/maps",PID);

    printf("Accesing the file :%s\n",fileName);

    fp = fopen(fileName,"r");

    if(fp == NULL)
    {
        printf("Unable to open file\n");
        return;
    }

    printf("--------------------------------------------------------\n");
    printf("---------------------Memory Layout----------------------\n");
    printf("--------------------------------------------------------\n");

    printf("--- header ---\n");

    while(fgets(line, sizeof(line), fp) != NULL)
    {
        char address[100], perm[10], offset[20], dev[20], details[300] = {'\0'}; 
        unsigned long inode;
        unsigned long start, end;
        unsigned long sizekb;
        char section[50];
        int Ret = 0;

        Ret = sscanf(line,"%s %s %s %s %lu %[^\n]", address, perm, offset, dev, &inode, details);

        if(Ret >= 5)
        {
            sscanf(address, "%lx-%lx", &start, &end);
            sizekb = (end - start) / 1024;

            GetSectionType(details, perm, section);

            if(strlen(details) == 0)
            {
                strcpy(details,"Anonymous");
            }

            printf("%lx %lx %lu %s %s %s\n", start, end, sizekb, perm, section, details);
        }
    }

    printf("--------------------------------------------------------\n");

    fclose(fp);
}

void ShowProcessInformation(int PID)
{
    FILE * fp = NULL;
    char line[80];
    char fileName[100];

    sprintf(fileName,"/proc/%d/status",PID);

    printf("Accesing the file :%s\n",fileName);

    fp = fopen(fileName,"r");

    if(fp == NULL)
    {
        printf("Unable to open file\n");
        return;
    }

    printf("--------------------------------------------------------\n");
    printf("------------------Process Information-------------------\n");
    printf("--------------------------------------------------------\n");

    while(fgets(line, sizeof(line), fp) != NULL)
    {
        if( (strncmp(line, "Name:", 5) == 0) ||
            (strncmp(line, "Pid:", 4) == 0) ||
            (strncmp(line, "State:", 6) == 0) ||
            (strncmp(line, "Threads:", 7) == 0)
        )
        {
            printf("%s\n",line);   
        }
        
    }

    printf("--------------------------------------------------------\n");
}
 
int main()
{
    int pid = 0;

    printf("--------------------------------------------------------\n");
    printf("------------- Marvellous Process Inspector -------------\n");
    printf("--------------------------------------------------------\n");

    printf("Enter the PID of a prosses that you want to inspect \n");
    scanf("%d",&pid);

    if(pid <= 0)
    {
        printf("Invalid PID\n");
        return -1;
    }

    ShowProcessInformation(pid);

    ShowMemoryLayout(pid);

    return 0;
}

/*
    TEXT/Code -> Binary  
    DATA      -> Globle variables
    Stack     -> Local Variable
    VDSO      -> virtual dynamic shared object
    VVAR      -> virtual Variables
    VSYSCALL  -> virtual System call page
    Other     -> other memory region
*/