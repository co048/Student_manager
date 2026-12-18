/*
                STDUENT RECORD MANAGER USING STRUCT
*/

#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

#define max 100

void add_student();
void view_record();
void search();
void edit();
void delete();
void ex_file();

struct records
{
   char name[100];
   int age;
   char grade;
};
struct records stduent[max];
int count;

int main(){
    int choice;
    printf("**** STUDENT RECORDS ****");
    do{
        printf("\n1.Add records\n2.Veiw all records\n3.Search\n4.Edit\n5.Delete\n6.External file\n7.EXIT");
        printf("\nEnter your choice: ");
        scanf(" %d",&choice);

        switch(choice){
            case 1:
            add_student();
            break;
            case 2:
            view_record();
            break;
            case 3:
            search();
            break;
            case 4:
            edit();
            break;
            case 5:
            delete();
            break;
            case 6:
            ex_file();
            break;
        }
        }while(choice != 7);

    return 0;
}

void add_student()
{
    int countr;
    char choice;
    char tname[max][100];
    printf("Enter the number of records you want to add: ");
    scanf(" %d",&countr);

    for(int i = 0 ; i < countr ; i++){
        int ch;
while((ch=getchar())!='\n'&& ch!=EOF){
    ;
}
        printf("\nEnter name: ");
        fgets(tname[count],sizeof(tname[count]),stdin);
        size_t len = strcspn(tname[count],"\n");
        if(tname[count][len] == '\n'){
            tname[count][len]='\0';
        }
        for(int j = 0;j< count ; j++){
        if(strcasecmp(tname[count],stduent[j].name)==0){
            printf("\nStudent wil this name already exists!\n");
            printf("\nDo you wish to save this anyway(y/n): ");
            scanf(" %c",&choice);
            choice=tolower(choice);
            if(choice == 'y'){
                break;
            }
            else if( choice =='n'){
                return;
            }
        }
        }
        strcpy(stduent[count].name,tname[count]);

        printf("\nEnter age: ");
        scanf(" %d",&stduent[count].age);

        printf("\nEnter grade: ");
        scanf(" %c",&stduent[count].grade);
        stduent[count].grade=toupper(stduent[count].grade);
        count++;
        memset(tname,0,sizeof(tname));
    }
}

void view_record()
{
    char choice;
    if(count == 0){
        printf("\n No records!\n");
        printf("You want to add records to the record(y/n):");
        scanf(" %c",&choice);
        choice=tolower(choice);
        if(choice == 'y'){
            add_student();
            
        }
        else if(choice == 'n'){
            return;
        }
    }
printf("\n");
for(int i = 0 ; i < count ; i++){
    printf("%d.Name=%s Age=%d Grade=%c\n",i+1,stduent[i].name,stduent[i].age,stduent[i].grade);
}
}

void search()
{
    char choice;
    if(count == 0){
        printf("\n No records!\n");
            return;
    }
    char search[100];
int ch;
while((ch=getchar())!='\n'&&ch!=EOF){
    ;
}
    printf("Enter the name to search: ");
    fgets(search,sizeof(search),stdin);
    size_t len = strcspn(search,"\n");
    if(search[len]=='\n'){
        search[len]='\0';
    }
int found =-1;
    for(int i = 0 ; i < count ; i++){
    if(strcasecmp(search,stduent[i].name)==0){
        found=i;
        break;
    }
}
if(found == -1){
    printf("\nInvalid name try again");
    return;
}
printf("\nName:%s Age:%d Grade:%c\n",stduent[found].name,stduent[found].age,stduent[found].grade);
}

void edit()
{
    if(count == 0){
        printf("\nNo records!\n");
        return;
    }
char nname[100];
int nage;
char ngrade;
char edit[100];
int nchoice;
int ch;
while((ch=getchar())!='\n'&& ch!= EOF){
    ;
}
printf("\nEnter the name of the student to edit records: ");
fgets(edit,sizeof(edit),stdin);
size_t len = strcspn(edit,"\n");
if(edit[len]=='\n'){
    edit[len]='\0';
}
int found =-1;
for(int i =0;i <count ;i++){
    if(strcasecmp(stduent[i].name,edit)==0){
        found =i;
        break;
    }
}
    if(found==-1){
        printf("ERROR!");
        return;
    }
    printf("\n1.Name\n2.Age\n3.Grade\n");
    printf("Enter choice to edit: ");
    scanf(" %d",&nchoice);

    switch(nchoice){
        case 1:
        while((ch=getchar())!='\n'&& ch!= EOF){
    ;
}
        printf("Enter new name for %s: ",edit);
        fgets(nname,sizeof(nname),stdin);
        size_t len = strcspn(nname,"\n");
        if(nname[len]=='\n'){
           nname[len]='\0';
}
strcpy(stduent[found].name,nname);
printf("\nName changed from %s to %s\n",edit,nname);
memset(nname,0,sizeof(nname));
memset(edit,0,sizeof(edit));
break;

case 2:
printf("Enter new age for %s: ",edit);
scanf(" %d",&nage);
printf("\nAge changed from %d to %d",stduent[found].age,nage);
stduent[found].age=nage;
nage=0;
break;

case 3:
printf("Enter new grade for %s: ",edit);
scanf(" %c",&ngrade);
ngrade=toupper(ngrade);
printf("\ngrade changed from %c to %c",stduent[found].grade,ngrade);
stduent[found].grade=ngrade;
ngrade=0;
break;
    }

}
 
void delete()
{
if(count == 0){
        printf("\nNo records!\n");
        return;
}
    char dname[max];
   int ch;
   int found=-1;
   while((ch=getchar())!='\n'&& ch!=EOF){
    ;
   }
    printf("\nEnter the name of the stduent to delete: ");
    fgets(dname,sizeof(dname),stdin);
    size_t len = strcspn(dname,"\n");
    if(dname[len]=='\n'){
        dname[len]='\0';
    }

    for(int i =0;i<count ;i++){
        if(strcasecmp(dname,stduent[i].name)==0){
            found =i;
            break;
        }
    }
if(found ==-1){
    printf("\nInvalid name\n");
    return;
}

stduent[found].age=stduent[found+1].age;
stduent[found].grade=stduent[found+1].grade;
strcpy(stduent[found].name,stduent[found+1].name);
printf("\nRecords deleted sucessfuly!\n");
count--;
}

void ex_file()
{
FILE *fptr;

fptr=fopen("Student records.txt","w");

if(fptr == NULL){
    printf("\nERROR!\n");
    return;
}
fprintf(fptr,"\nSr.no Name Age Grade\n");
for(int i = 0 ; i < count ; i++){
    fprintf(fptr,"%d     %s %d  %c\n",i+1,stduent[i].name,stduent[i].age,stduent[i].grade);//prints the records of the studnets
   }
   fclose(fptr);//closes the file
   printf("File created succesfully");//sucessful messsage
}