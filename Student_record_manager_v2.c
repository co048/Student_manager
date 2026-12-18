/*
 * Student info system using SQLite3
 * SQL syntaxs are copied from chat-GPT
 * because idk SQL
 */
#include"sqlite3.h"
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>


#define  FLAG (SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE) // flag for sqlite3_open

void create_table(sqlite3 *database,sqlite3_stmt **stmt); // to create a table
void insert_data(sqlite3 *database,sqlite3_stmt **stmt);//to insert data into the database
void view_all_data(sqlite3 *database,sqlite3_stmt **stmt);// to view all the data of the students
void search_student(sqlite3 *database, sqlite3_stmt **stmt);//search a perticular student
void delete_data(sqlite3 *database,sqlite3_stmt **stmt);
void update_student(sqlite3 *database, sqlite3_stmt **stmt);
void create_external_file(sqlite3 *database, sqlite3_stmt **stmt);

int main(void)
{

    int option=-1;// stores users choice

    sqlite3 *db; //sqlite database connection pointer
    sqlite3_stmt *stmt; //sqlite statement pointer
    
int file=sqlite3_open_v2("Student_records.db",&db,FLAG,NULL);// opens the database

if(file != SQLITE_OK){
    printf("ERROR:%s",sqlite3_errmsg(db));  // prints the error msg and exits the program if there was a error opening or creating the data base
    return 1;
}
create_table(db,&stmt); // creates a table to store stududents information

    while(option){
                printf("\n1. Insert Student");
                printf("\n2. Display all Students");
                printf("\n3. Search Student");
                printf("\n4. Delete Student");
                printf("\n5. Update Student");
                printf("\n6. Create a text file");    // prints the options 
                printf("\n0. Exit");

                printf("\nEnter choice: ");
                scanf("%d", &option);         // store the users choice 

                switch(option){
                    case 1:
                        insert_data(db,&stmt);
                        break;
                    case 2:
                        view_all_data(db,&stmt);        // runs the function the user choose
                        break;
                    case 3:
                        search_student(db,&stmt);
                        break;
                    case 4:
                        delete_data(db,&stmt);
                        break;
                    case 5:
                        update_student(db,&stmt);
                        break;
                    case 6:
                        create_external_file(db,&stmt);
                        break;
                    
                }
                
    }
    sqlite3_close(db); // closes the database
    return 0;
}

void create_table(sqlite3 *database,sqlite3_stmt **stmt)
{
    char *command={"CREATE TABLE IF NOT EXISTS students ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                    "name TEXT NOT NULL,"                  // command to create the table
                    "age INTEGER,"
                    "grade TEXT);"};


    sqlite3_prepare_v2(database,command,-1,stmt,NULL);//prepares statement
    sqlite3_step(*stmt);     //steps or runs the statement
    sqlite3_finalize(*stmt); // destroys the statement
}

void insert_data(sqlite3 *database,sqlite3_stmt **stmt)
{
    char *command={"INSERT INTO students (name, age, grade) VALUES (?, ?, ?);"};  // command to inser the data into database
    char name[60+1]; // name variable
    int age;   // age variable
    char grade; //grade variable

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
    printf("Enter the name of the student: ");
    fgets(name,sizeof(name),stdin);       // stores the name
    name[strcspn(name,"\n")]='\0';

    printf("Enter the age of the student: ");
    scanf("%d",&age);         // stores the age

    printf("Enter the grade of the student: ");
    scanf(" %c",&grade);     // stores tha grade
    grade=toupper(grade);   // converts the grade to uppercase if the grade is in lowercase

    sqlite3_prepare_v2(database,command,-1,stmt,NULL); // prepares the statement
    sqlite3_bind_text(*stmt, 1, name, -1,SQLITE_TRANSIENT);//stores the name in the databse
    sqlite3_bind_int(*stmt, 2, age);//stores the age in database
    sqlite3_bind_text(*stmt,3,(char []) {grade,'\0'},-1,SQLITE_TRANSIENT); //stors the grade in data base 
    sqlite3_step(*stmt); //runs the command 
    sqlite3_finalize(*stmt);// destroys the earlier statement
}

void view_all_data(sqlite3 *database,sqlite3_stmt **stmt)
{
    char *command="SELECT * FROM students;";// view all data command for sql
    int found=0; // found variable
    printf("\n");
    printf("===============================================\n");
    printf("             STUDENT RECORDS                  \n");
    printf("===============================================\n");

    printf("%-5s %-25s %-10s %-10s\n",
           "ID", "NAME", "AGE", "GRADE");//prints the header

    printf("--------------------------------------------------------\n");

    sqlite3_prepare_v2(database,command,-1,stmt,NULL);// prepares the sql statement

    while(sqlite3_step(*stmt) == SQLITE_ROW){
        found=1;// found is 1 if there is data to display
        printf("%-5d %-25.25s %-10d %-10s\n",
            sqlite3_column_int(*stmt,0),
            sqlite3_column_text(*stmt,1), //prints the list of the students
            sqlite3_column_int(*stmt,2),
            sqlite3_column_text(*stmt,3));
    }
    if(!found)
        printf("NO RECORDS!\n"); //checks if found is 0 and prints if there are no students added
    
    sqlite3_finalize(*stmt);//destrories the statement
    printf("========================================================\n");

}


void search_student(sqlite3 *database, sqlite3_stmt **stmt)
{
    char *command="SELECT * FROM students WHERE name = ? COLLATE NOCASE;";//sql command to search for the student
    char name[60+1];//store the name to search
    int found=0; //found variable

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF); // clears newline buffer
    
    printf("Enter the name of the student to search: ");
    fgets(name,sizeof(name),stdin); // gets the name to search
    name[strcspn(name,"\n")]='\0';

    sqlite3_prepare_v2(database,command,-1,stmt,NULL);//prepares the statement

    sqlite3_bind_text(*stmt,1,name,-1,SQLITE_TRANSIENT);// stores the name in the sql statement
    printf("%-5s %-25s %-10s %-10s\n",
           "ID", "NAME", "AGE", "GRADE"); //prints the header

    while(sqlite3_step(*stmt) ==SQLITE_ROW){
        found=1;//found is 1 if name is found 
        printf("%-5d %-25.25s %-10d %-10s\n",
            sqlite3_column_int(*stmt,0),
            sqlite3_column_text(*stmt,1), // prints the students information
            sqlite3_column_int(*stmt, 2),
            sqlite3_column_text(*stmt,3));
    }
    if(!found)
        printf("NO STUDENT FOUND !\n"); //if found is 0 this prints
    sqlite3_finalize(*stmt);//destroies  the statement
}

void delete_data(sqlite3 *database,sqlite3_stmt **stmt)
{
    char *command_display="SELECT * FROM students WHERE id = ?;";//sqlite command to display the students information before deleting it
    char *command_delete="DELETE FROM students WHERE id = ?;";//the delete command
    char *command_id="DELETE FROM sqlite_sequence WHERE name = 'students' AND NOT EXISTS (SELECT 1 FROM students);";
    
    char confirmation;// stores the users conirmation
    int id;//stores the id of the student to delete the data
    int found=0;// found varibale

    printf("Enter id of the student to delete:");
    scanf("%d",&id);//gets the id of the student to delete

    sqlite3_prepare_v2(database,command_display,-1,stmt,NULL);//prepares the statement

    sqlite3_bind_int(*stmt,1,id);//inserts the value in the id ?

    printf("%-5s %-25s %-10s %-10s\n",
           "ID", "NAME", "AGE", "GRADE");// prints the header
    while(sqlite3_step(*stmt) == SQLITE_ROW){
        found=1; //turn 1 if the student is found
        printf("%-5d %-25.25s %-10d %-10s\n",
            sqlite3_column_int(*stmt,0),
            sqlite3_column_text(*stmt,1),  // prints the students information
            sqlite3_column_int(*stmt,2),
            sqlite3_column_text(*stmt,3));
    }
    if(!found)
        printf("No ID Found try again!\n"); //prints if the student is not found
    sqlite3_finalize(*stmt); //destroies the display_command

    if(found){
    printf("Do you want to delete this student(y for yes ,n for no):"); //asks for the confirmation of the user before deleteion
    scanf(" %c",&confirmation);
    confirmation=tolower(confirmation); // converts the character to lowercase if user enetered uppercase character

    if(confirmation == 'y'){
        sqlite3_prepare_v2(database,command_delete,-1,stmt,NULL);
        sqlite3_bind_int(*stmt,1,id);
        
        if(sqlite3_step(*stmt) == SQLITE_DONE){
            if (sqlite3_changes(database) > 0)
                        printf("Student deleted successfully!\n");  // deletes the studentes data
            sqlite3_finalize(*stmt); //destroes the delete dommand
            sqlite3_prepare_v2(database,command_id,-1,stmt,NULL);//prepares the command which checks if there are any students in the db
            sqlite3_step(*stmt); //runs the comand
            sqlite3_finalize(*stmt); //destroies the  check zero command
        }
    }
    }
    else if(confirmation =='n'){
        printf("Deletion cancelled!\n");// cancels the deletion if the user answer no
        sqlite3_finalize(*stmt);
    }
    
}

void update_student(sqlite3 *database, sqlite3_stmt **stmt)
{
    char command_update[150+1];
    char *command_display="SELECT * FROM students WHERE id = ?;";// command to store the name of the selected student
    int id;
    int choice;
    int found=0;
    int age;          // Variable to store the users data and choice
    char grade;
    char name[60+1];
    char dname[60+1];

    printf("Enter the id of to search: ");
    scanf("%d",&id);                //gets the users choice
    
    sqlite3_prepare_v2(database,command_display,-1 ,stmt,NULL); //prepares the statement to store the name in dname variable
    sqlite3_bind_int(*stmt,1,id);

    while(sqlite3_step(*stmt) == SQLITE_ROW){
        found=1; //updates the found variable to 1
        strcpy(dname, (const char *)sqlite3_column_text(*stmt, 1)); // copies the name from data base to dname 
    }
    sqlite3_finalize(*stmt);
    if(!found){
        printf("No user found try again!\n"); //prints if the found variable is 0
    }

    if(found){
        printf("\n1.Name 2.Age 3.Grade\n");
        scanf("%d",&choice);    //prints the menu to choose update the data of student

        switch (choice) {
        case 1://runs if the user chooses to update the name
            strcpy(command_update,"UPDATE students SET name = ? WHERE id = ?;");
            sqlite3_prepare_v2(database,command_update,-1,stmt,NULL);
            
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF); // clears newline buffer
            printf("Enter the new name for %s:",dname);
            fgets(name,sizeof(name),stdin);
            name[strcspn(name,"\n")]='\0';
           sqlite3_bind_text(*stmt,1,name,-1,SQLITE_TRANSIENT); 
           sqlite3_bind_int(*stmt,2,id);
           if (sqlite3_step(*stmt) == SQLITE_DONE) {
               if (sqlite3_changes(database) > 0)
                   printf("name updated successfull!\n");
               else
                   printf("No changes were made!\n");
           }
           sqlite3_finalize(*stmt);
           break;
        case 2://runs if the user chooses to update age
            strcpy(command_update,"UPDATE students SET age = ? WHERE id = ?;");
            sqlite3_prepare_v2(database,command_update,-1,stmt,NULL);
            printf("\nEnter the new age for %s: ",dname);
            scanf("%d",&age);
            sqlite3_bind_int(*stmt,1,age);
            sqlite3_bind_int(*stmt,2,id);
            if (sqlite3_step(*stmt) == SQLITE_DONE) {
                if (sqlite3_changes(database) > 0)
                    printf("Age updated sucessfully!\n");
                else
                    printf("No changes were made!\n");
            }
            sqlite3_finalize(*stmt);
            break;
        case 3://runs if the user chooses to update grade
            strcpy(command_update,"UPDATE students SET grade = ? WHERE id = ?;");
            sqlite3_prepare_v2(database,command_update,-1,stmt,NULL);
            printf("\nEnter the updated grade for %s: ",dname);
            scanf(" %c",&grade);
            grade=toupper(grade);
            sqlite3_bind_text(*stmt,1,(char[]){grade, '\0'},-1,SQLITE_TRANSIENT);
            sqlite3_bind_int(*stmt,2,id);
            if (sqlite3_step(*stmt) == SQLITE_DONE) {
                if (sqlite3_changes(database) > 0)
                    printf("Student updated successfully!\n");
                else
                    printf("No changes were made!\n");
            }
            sqlite3_finalize(*stmt);
            break;
        default://prints if any other answer is entered
            printf("\nInvalid option!\n");
        }
        
    }
    
}

void create_external_file(sqlite3 *database, sqlite3_stmt **stmt)
{
    FILE *fp; //file pointer
    char *command="SELECT * FROM students;";//command to select the data from database

    if((fp=fopen("Students_records.txt","w+")) == NULL){
        printf("ERROR!\n"); //prints if the file pointer return NULL
        exit(EXIT_FAILURE);
    }

    sqlite3_prepare_v2(database,command,-1,stmt,NULL);//prepares the sql statement

    fprintf(fp,"%-5s | %-25s | %-5s | %-7s\n",
           "ID", "NAME", "AGE", "GRADE");
    while(sqlite3_step(*stmt) == SQLITE_ROW){
        
        fprintf(fp,"%-5d | %25.25s | %-5d | %-7s\n",
        sqlite3_column_int(*stmt,0),
        sqlite3_column_text(*stmt,1),  //prints all the data into a txt file
        sqlite3_column_int(*stmt,2),
        sqlite3_column_text(*stmt,3));
    }

    printf("\nFile sucessfully created!\n"); //prints when all the data is copied sucessfully
    sqlite3_finalize(*stmt);
    fclose(fp);
}