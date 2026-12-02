/*
Program Name: EECS 348 Assignment 7 - Mysql table modifier
Description: This program modifies the sql tables contained in assignment7SQLtables.zip and submits queries
Inputs:File Containing SQL databases
Outputs:Modified SQL databases, based on the 12 listed changes
Collaborators:
Other Sources: Claude
Author: Wyatt Corcoran
Created: 11/28/2026
Last modified:12/1/2026
Compile g++ Assignment7.cpp -o Assignment7 -lmysqlcppconn
Run: ./Assignment7.exe
*/
// The following are a list of required helper includes for accessing the MYSQL server
#include <mysql_driver.h>                  // Includes MySQL driver interface
#include <mysql_connection.h>              // Includes MySQL connection class
#include <cppconn/statement.h>             // Includes SQL statement interface
#include <cppconn/resultset.h>             // Includes SQL result set interface
#include <cppconn/exception.h>             // Includes SQL exception handling
#include <cppconn/prepared_statement.h>    // Includes prepared statement interface
#include <cppconn/resultset_metadata.h>    // Includes result set metadata interface


#include <algorithm>  //Allows for checking if an element from one sorted range is present in another sorted range
#include <cstddef>    //Helps with pointer managment, used to fix a memory bug
#include <exception>  //Manages error handling, Also a part of fixing the memory leaking
#include <iomanip>    //Helper for STDIO and IOSTREAM allows for formatting
#include <iostream>   //Standard IO library for CPP
#include <memory>     //Allows for dynamic memory allocation, used to improve complexity
#include <stdexcept>  //Adds more standard exceptions for error handling
#include <string>     //Allows strings to be used, all of the SQL queries are stored as strings 
#include <vector>     //Allows for vectors (lists) to be used.

// This function Prints a +-----+ border line that matches the column widths.
void printBorder(const std::vector<std::size_t>& widths) { //Takes size inputs for the object that needs boardered
    std::cout << '+';//Outputs + to signify intersections
    for (std::size_t width : widths) {
        for (std::size_t i = 0; i < width + 2; ++i) {//Iterates through the length +2 (for each side)
            std::cout << '-';//Adds a ----- to signify the boarder
        }//Closes inner for loop
        std::cout << '+';//Row edges also need the +
    }//closes outer for loop
    std::cout << '\n';//Newline at the end of the boarder row
}//Closes funct

// This functuion Prints one table row, using the same logic as the previous
void printRow(const std::vector<std::string>& row,//input takes row len
              const std::vector<std::size_t>& widths) {//input takes row width
    std::cout << '|';//Prints | at the row 
    for (std::size_t i = 0; i < row.size(); ++i) {//Iterates based on row size
        std::cout << ' ' << std::left//Blank space fills between the column lines
                  << std::setw(static_cast<int>(widths[i])) << row[i] << " |";//sets the output field width for the next printed item
    }//ends the for loop
    std::cout << '\n';
}//ends the function

// This function Prints any result set as a table, sizing each column to fit its data.
void printResultSet(sql::ResultSet& results) {//Results set is a formatted output from the SQL
    sql::ResultSetMetaData* meta = results.getMetaData();//This is a SQL specific pulling function
    const unsigned int columns = meta->getColumnCount();//Grabs the column count directly from the sqlfunct getColcount

    std::vector<std::string> headers;//Headers are managed as a list of strings
    std::vector<std::size_t> widths;//Width is managed as a list of ints
    for (unsigned int c = 1; c <= columns; ++c) {//Assigns the cols
        headers.push_back(meta->getColumnLabel(c).c_str());//takes the col label from the query
        widths.push_back(headers.back().size());//same for the widths
    }

    std::vector<std::vector<std::string> > rows;//Makes a 2d vector of the rows
    while (results.next()) {//Uses .next to grab info from the DB
        std::vector<std::string> row;// Rows stored as a 2d list of strings
        for (unsigned int c = 1; c <= columns; ++c) {//For each row iterates through each tied column
            std::string value = "NULL";//Default value is NULL
            if (!results.isNull(c)) {//Check if the current NODE is a real value
                value = results.getString(c).c_str();//set value to the value from the SQL db if one exists
            }//end if loop
            widths[c - 1] = std::max(widths[c - 1], value.size());//Update width funct
            row.push_back(value);//add the value to the rows vector
        }//end for loop
        rows.push_back(row);//push the full row to the collect list of rows
    }//end while
    //This subsection of the function manages the full printing 
    printBorder(widths);//Prints a boarder based on the widths value
    printRow(headers, widths);//Prints each rows headers, uses the widths value
    printBorder(widths);//Prints the boarder below the header
    for (const std::vector<std::string>& row : rows) {//For each row 
        printRow(row, widths);//prints the respective row
    }//end for loop
    printBorder(widths);//prints bottom boarder
    std::cout << "(" << rows.size() << (rows.size() == 1 ? " row)" : " rows)")//Outputs row size
              << '\n';//Newline added at the end
}//end funct

// Prints the query number and its description.
void printHeading(int number, const std::string& description) {//Takes the number of the query 1-12 and the full desc
    std::cout << '\n' << number << ". " << description << '\n';//Prints number. description with a newline
}//end funct

// Executes a SQL select statment
void runSelect(sql::Connection& connection, const std::string& query) {//Uses the connection method to link to sql methods
    std::unique_ptr<sql::Statement> statement(connection.createStatement());//Makes the statment
    std::unique_ptr<sql::ResultSet> results(statement->executeQuery(query));//Executes the query
    printResultSet(*results);//Prints the final results
}//end funct

// Runs a statement that returns no result set.
void runCommand(sql::Connection& connection, const std::string& command) {//Uses the connection method to link to sql methods
    std::unique_ptr<sql::Statement> statement(connection.createStatement());//Creates the statment
    statement->execute(command);//Runs without printing
}//end funct

// Displays the whole Student table 
void showStudentTable(sql::Connection& connection) {//Uses the connection method to link to sql methods
    runSelect(connection, "SELECT * FROM Student ORDER BY StdNo");//Runs the command to print the whole student table
}//end funct

// This function creates the tables with the initial data for the database
void createTables(sql::Connection& connection) {//Uses the connection method
    const char* const commands[] = {//declares an array of strings for all the following appends to the command vector

        // Student info
        "DROP TABLE IF EXISTS Student",//Included for error handling, removes the table if it exists already
        "CREATE TABLE Student ("//Makes the student table
        "  StdNo CHAR(11), "//Student number max 11 characters
        "  StdFirstName VARCHAR(50), "//Student name max len 50
        "  StdLastName VARCHAR(50), "//Student last name max len 50
        "  StdCity VARCHAR(50), "//City name max len 50
        "  StdState CHAR(2), "//States use 2 letter abbreviations
        "  StdZip CHAR(10), "//Zip code max len 10
        "  StdMajor CHAR(6), "//Major max len 6
        "  StdClass CHAR(6), "//Class max len 6
        "  StdGPA DECIMAL(3,2) DEFAULT 0, "//GPA, allowed as a decimal
        "  PRIMARY KEY (StdNo)"//PRIMARY KEY prevents duplicates
        ")",
        "INSERT INTO Student "//Inserts all the following
        "(StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) "//headder
        "VALUES "//The following includes all values for students
        "('123-45-6789', 'HOMER', 'WELLS', 'SEATTLE', 'WA', 'IS', 'FR', 3.00, '98121-1111'),"
        "('124-56-7890', 'BOB', 'NORBERT', 'BOTHELL', 'WA', 'FIN', 'JR', 2.70, '98011-2121'),"
        "('234-56-7890', 'CANDY', 'KENDALL', 'TACOMA', 'WA', 'ACCT', 'JR', 3.50, '99042-3321'),"
        "('345-67-8901', 'WALLY', 'KENDALL', 'SEATTLE', 'WA', 'IS', 'SR', 2.80, '98123-1141'),"
        "('456-78-9012', 'JOE', 'ESTRADA', 'SEATTLE', 'WA', 'FIN', 'SR', 3.20, '98121-2333'),"
        "('567-89-0123', 'MARIAH', 'DODGE', 'SEATTLE', 'WA', 'IS', 'JR', 3.60, '98114-0021'),"
        "('678-90-1234', 'TESS', 'DODGE', 'REDMOND', 'WA', 'ACCT', 'SO', 3.30, '98116-2344'),"
        "('789-01-2345', 'ROBERTO', 'MORALES', 'SEATTLE', 'WA', 'FIN', 'JR', 2.50, '98121-2212'),"
        "('876-54-3210', 'CRISTOPHER', 'COLAN', 'SEATTLE', 'WA', 'IS', 'SR', 4.00, '98114-1332'),"
        "('890-12-3456', 'LUKE', 'BRAZZI', 'SEATTLE', 'WA', 'IS', 'SR', 2.20, '98116-0021'),"
        "('901-23-4567', 'WILLIAM', 'PILGRIM', 'BOTHELL', 'WA', 'IS', 'SO', 3.80, '98113-1885')",

        // Faculty
        "DROP TABLE IF EXISTS Faculty",//Same remove if it exists logic
        "CREATE TABLE Faculty ("//Initalizes the table with the following logic
        "  FacNo CHAR(11), "//Fac number max len 11
        "  FacFirstName VARCHAR(30), "//Fac first name max len 30
        "  FacLastName VARCHAR(30), "//Fac last name max len 30
        "  FacCity VARCHAR(30), "//Fac city max len 30
        "  FacState CHAR(2), "//States us 2 character codes
        "  FacDept CHAR(10), "//max 10 digit department code
        "  FacRank CHAR(4), "//Rank code max 4 digits
        "  FacSalary DECIMAL(10,2), "//Salary allows decimals to the cent
        "  FacSupervisor CHAR(11), "//Supervisor Name
        "  FacHireDate DATE, "//YEAR-MONTH-DAY
        "  FacZipCode CHAR(10), "//Zip code len 10
        "  PRIMARY KEY (FacNo)"//Unique identifier
        ")",
        "INSERT INTO Faculty "//Insert
        "(FacNo, FacFirstName, FacLastName, FacCity, FacState, FacDept, FacRank, FacSalary, FacSupervisor, FacHireDate, FacZipCode) "
        "VALUES "//format, then includes all the following in the query
        "('543-21-0987', 'VICTORIA', 'EMMANUEL', 'BOTHELL', 'WA', 'MS','PROF', 120000.0, NULL, '2008-04-15', '98011-2242'),"
        "('765-43-2109', 'NICKI', 'MACON', 'BELLEVUE', 'WA', 'FIN', 'PROF', 65000.00, NULL, '2009-04-11', '98015-9945'),"
        "('654-32-1098', 'LEONARD', 'FIBON', 'SEATTLE', 'WA', 'MS', 'ASSC', 70000.00, '543-21-0987', '2006-05-01', '98121-0094'),"
        "('098-76-5432', 'LEONARD', 'VINCE', 'SEATTLE', 'WA', 'MS', 'ASST', 35000.00, '654-32-1098', '2007-04-10', '98111-9921'),"
        "('876-54-3210', 'CRISTOPHER', 'COLAN', 'SEATTLE', 'WA', 'MS', 'ASST', 40000.00, '654-32-1098', '2011-03-01', '98114-1332'),"
        "('987-65-4321', 'JULIA', 'MILLS', 'SEATTLE', 'WA', 'FIN', 'ASSC', 75000.00, '765-43-2109', '2012-03-15', '98114-9954')",

        // Course
        "DROP TABLE IF EXISTS Course",//Same drop logic
        "CREATE TABLE Course ("//Inits a new table
        "  CourseNo CHAR(6), "//Course number max 6 
        "  CrsDesc VARCHAR(50), "//description is allowed to 50 char
        "  CrsUnits INTEGER, "//Units represents hours, any int excepted
        "  PRIMARY KEY (CourseNo)"//Unique identifier, course number
        ")",
        "INSERT INTO Course "//Inserts 
        "(CourseNo, CrsDesc, CrsUnits) "
        "VALUES "//The prior values for all the following
        "('FIN300', 'FUNDAMENTALS OF FINANCE', 4),"
        "('FIN450', 'PRINCIPLES OF INVESTMENTS', 4),"
        "('FIN480', 'CORPORATE FINANCE', 4),"
        "('IS320', 'FUNDAMENTALS OF BUSINESS PROGRAMMING', 4),"
        "('IS460', 'SYSTEMS ANALYSIS', 4),"
        "('IS470', 'BUSINESS DATA COMMUNICATIONS', 4),"
        "('IS480', 'FUNDAMENTALS OF DATABASE MANAGEMENT', 4)",

        // Offering
        "DROP TABLE IF EXISTS Offering",//Prevents duplicates or errors from attempts to create them
        "CREATE TABLE Offering ("//creates a new table
        "  OfferNo INTEGER, "//Number is an intiger
        "  CourseNo CHAR(6), "//Course number is 6 digits
        "  OffTerm CHAR(6), "//Term 6 characters
        "  OffYear INTEGER, "//year allows any int
        "  OffLocation VARCHAR(30), "//Location can be 30 chars
        "  OffTime VARCHAR(10), "//Formatted xx:xx:xx
        "  FacNo CHAR(11), "//Facno  for respective instructor
        "  OffDays CHAR(6) DEFAULT 'MW', "//List of days in MTWTHF scheme
        "  PRIMARY KEY (OfferNo)"//Unique value for this table
        ")",
        "INSERT INTO Offering "//Inserts all the following information into the new table
        "(OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) "
        "VALUES "
        "(1111, 'IS320', 'SUMMER', 2020, 'BLM302', '10:30:00', NULL, 'MW'),"
        "(1234, 'IS320', 'FALL', 2019, 'BLM302', '10:30:00', '098-76-5432', 'MW'),"
        "(2222, 'IS460', 'SUMMER', 2019, 'BLM412', '13:30:00', NULL, 'TTH'),"
        "(3333, 'IS320', 'SPRING', 2020, 'BLM214', '08:30:00', '098-76-5432', 'MW'),"
        "(4321, 'IS320', 'FALL', 2019, 'BLM214', '15:30:00', '098-76-5432', 'TTH'),"
        "(4444, 'IS320', 'WINTER', 2020, 'BLM302', '15:30:00', '543-21-0987', 'TTH'),"
        "(5555, 'FIN300', 'WINTER', 2020, 'BLM207', '08:30:00', '765-43-2109', 'MW'),"
        "(5678, 'IS480', 'WINTER', 2020, 'BLM302', '10:30:00', '987-65-4321', 'MW'),"
        "(5679, 'IS480', 'SPRING', 2020, 'BLM412', '15:30:00', '876-54-3210', 'TTH'),"
        "(6666, 'FIN450', 'WINTER', 2020, 'BLM212', '10:30:00', '987-65-4321', 'TTH'),"
        "(7777, 'FIN480', 'SPRING', 2020, 'BLM305', '13:30:00', '765-43-2109', 'MW'),"
        "(8888, 'IS320', 'SUMMER', 2020, 'BLM405', '13:30:00', '654-32-1098', 'MW'),"
        "(9876, 'IS460', 'SPRING', 2020, 'BLM307', '13:30:00', '654-32-1098', 'TTH')",

        // Enrollment
        "DROP TABLE IF EXISTS Enrollment",//Error handling logic
        "CREATE TABLE Enrollment ("//Creates a clean table
        "  OfferNo INTEGER, "//Offernumber is an int
        "  StdNo CHAR(11), "//Student num max 11 char
        "  EnrGrade DECIMAL(3,2), "// Grade goes to 2 decimal places
        "  PRIMARY KEY (OfferNo, StdNo)"//Key uses both student and offer number as the unique identifier
        ")",
        "INSERT INTO Enrollment "//inserts all of the enrolled courses
        "(OfferNO, StdNo, EnrGrade) "
        "VALUES "
        "(1234, '123-45-6789', 3.30),"
        "(1234, '234-56-7890', 3.50),"
        "(1234, '345-67-8901', 3.20),"
        "(1234, '456-78-9012', 3.10),"
        "(1234, '567-89-0123', 3.80),"
        "(1234, '678-90-1234', 3.40),"
        "(4321, '123-45-6789', 3.50),"
        "(4321, '124-56-7890', 3.20),"
        "(4321, '789-01-2345', 3.50),"
        "(4321, '876-54-3210', 3.10),"
        "(4321, '890-12-3456', 3.40),"
        "(4321, '901-23-4567', 3.10),"
        "(5555, '123-45-6789', 3.20),"
        "(5555, '124-56-7890', 2.70),"
        "(5678, '123-45-6789', 3.20),"
        "(5678, '234-56-7890', 2.80),"
        "(5678, '345-67-8901', 3.30),"
        "(5678, '456-78-9012', 3.40),"
        "(5678, '567-89-0123', 2.60),"
        "(5679, '123-45-6789', 2.00),"
        "(5679, '124-56-7890', 3.70),"
        "(5679, '678-90-1234', 3.30),"
        "(5679, '789-01-2345', 3.80),"
        "(5679, '890-12-3456', 2.90),"
        "(5679, '901-23-4567', 3.10),"
        "(6666, '234-56-7890', 3.10),"
        "(6666, '567-89-0123', 3.60),"
        "(7777, '876-54-3210', 3.40),"
        "(7777, '890-12-3456', 3.70),"
        "(7777, '901-23-4567', 3.40),"
        "(9876, '124-56-7890', 3.50),"
        "(9876, '234-56-7890', 3.20),"
        "(9876, '345-67-8901', 3.20),"
        "(9876, '456-78-9012', 3.40),"
        "(9876, '567-89-0123', 2.60),"
        "(9876, '678-90-1234', 3.30),"
        "(9876, '901-23-4567', 4.00),"
        "(1111, '901-23-4567', 0.00)",
    };//end commands

    for (const char* command : commands) {//For each command in the list above
        runCommand(connection, command);//Run those commands
    }//end for loop
    std::cout << "\nCreated and loaded the five tables.\n";//Final message to confirm successful run
}//end function
//all of the following queries use the connection method to run all of the respective queries
// ===== Query 1 =====
void query1(sql::Connection& connection) {
    printHeading(1,
        "Retrieve all student information for those whose major is 'IS' "
        "from the Student table.");//heading text
    runSelect(connection,
        "SELECT * FROM Student "
        "WHERE StdMajor = 'IS' "
        "ORDER BY StdNo");//Selects all students with the IS major
}//end function

// ===== Query 2 =====
void query2(sql::Connection& connection) {
    printHeading(2,
        "Retrieve the student numbers (StdNo) of students who have "
        "enrolled in more than two courses from the Enrollment table.");//Heading text
    runSelect(connection,
        "SELECT StdNo FROM Enrollment "
        "GROUP BY StdNo "
        "HAVING COUNT(*) > 2 "
        "ORDER BY StdNo");//Finds all students with > 2 enrolled classes, 3+
}//end funct

// ===== Query 3 =====
void query3(sql::Connection& connection) {
    printHeading(3,
        "List the first and last names of all professors from the "
        "Faculty table who have been employed for more than 15 years as "
        "of 2025, including those hired in 2010 or earlier.");//Heading text
    runSelect(connection,
        "SELECT FacFirstName, FacLastName FROM Faculty "
        "WHERE YEAR(FacHireDate) <= 2010 "
        "ORDER BY FacLastName, FacFirstName");//Returns facfirstname and faclastname for each fac member hired more than 15 years ago
}//end function

// ===== Query 4 =====
void query4(sql::Connection& connection) {
    printHeading(4,
        "Retrieve all course numbers from the Offering table that were "
        "offered in Summer 2020.");//Heading text
    runSelect(connection,
        "SELECT DISTINCT CourseNo FROM Offering "
        "WHERE OffTerm = 'SUMMER' AND OffYear = 2020 "
        "ORDER BY CourseNo");//Finds all distinct course numbers offered term SUMMER 2020.
}//end

// ===== Query 5 =====
void query5(sql::Connection& connection) {
    printHeading(5,
        "List the first and last names of all professors from the "
        "Faculty table who live in Zip code 98114.");//Heading text
    runSelect(connection,
        "SELECT FacFirstName, FacLastName FROM Faculty "
        "WHERE FacZipCode LIKE '98114%' "
        "ORDER BY FacLastName, FacFirstName");//Returns all Faculty with the current zip code 98114
}//end

// ===== Query 6 =====
void query6(sql::Connection& connection) {
    printHeading(6,
        "Retrieve the second-highest GPA from the Student table.");//Heading text
    runSelect(connection,
        "SELECT DISTINCT StdGPA AS SecondHighestGPA FROM Student "
        "ORDER BY StdGPA DESC "
        "LIMIT 1 OFFSET 1");//Finds the student with the second highest GPA (3.8)
}//end

// ===== Query 7 =====
void query7(sql::Connection& connection) {
    printHeading(7,
        "Retrieve the first and last names of individuals who appear in "
        "both the Student and Faculty tables.");//Heading text
    runSelect(connection,
        "SELECT DISTINCT s.StdFirstName AS FirstName, "
        "       s.StdLastName AS LastName "
        "FROM Student s "
        "INNER JOIN Faculty f "
        "    ON s.StdFirstName = f.FacFirstName "
        "   AND s.StdLastName = f.FacLastName "
        "ORDER BY LastName, FirstName");//finds instances where fac and std names are the same and returns them
}//end

// ===== Query 8 =====
void query8(sql::Connection& connection) {
    printHeading(8,
        "Retrieve the student number (StdNo), first and last names, and "
        "the number of selected courses from the Student and Enrollment "
        "tables.");//Heading text
    runSelect(connection,
        "SELECT s.StdNo, s.StdFirstName, s.StdLastName, "
        "       COUNT(e.OfferNo) AS CourseCount "
        "FROM Student s "
        "LEFT JOIN Enrollment e ON s.StdNo = e.StdNo "
        "GROUP BY s.StdNo, s.StdFirstName, s.StdLastName "
        "ORDER BY s.StdNo");//Returns the following information about each student first, last and number of courses
}//end

// ===== Query 9 =====
void query9(sql::Connection& connection) {
    printHeading(9,
        "Retrieve the first and last names of professors, along with "
        "their salaries, for the top three highest-paid professors from "
        "the Faculty table.");//Heading text
    runSelect(connection,
        "SELECT FacFirstName, FacLastName, FacSalary FROM Faculty "
        "ORDER BY FacSalary DESC, FacLastName, FacFirstName "
        "LIMIT 3");//Limited to printing the 3 highest paid staff members
}//end

// ===== Query 10 =====
void query10(sql::Connection& connection) {
    printHeading(10,
        "Insert a junior CS student named ALICE SMITH from TOPEKA, KS, "
        "Zip 66610-1234, with student number 888-88-8888 and a GPA of "
        "3.85 into the Student table. Then display the updated table "
        "using SELECT * FROM Student.");//Header
    runCommand(connection,
        "INSERT INTO Student (StdNo, StdFirstName, StdLastName, StdCity, "
        "StdState, StdZip, StdMajor, StdClass, StdGPA) "
        "VALUES ('888-88-8888', 'ALICE', 'SMITH', 'TOPEKA', "
        "'KS', '66610-1234', 'CS', 'JR', 3.85)");//Adds a new student to the table
    showStudentTable(connection);
}//end

// ===== Query 11 =====
void query11(sql::Connection& connection) {
    printHeading(11,
        "Retrieve all student information from the Student table for "
        "students who do not have any enrollment records in the "
        "Enrollment table.");//Header
    runSelect(connection,
        "SELECT * FROM Student s "
        "WHERE NOT EXISTS ("
        "    SELECT 1 FROM Enrollment e "
        "    WHERE e.StdNo = s.StdNo) "
        "ORDER BY s.StdNo");//Returns all students with no enrollment records, including the previously added one
}//end

// ===== Query 12 =====
void query12(sql::Connection& connection, const std::string& newZip) {
    printHeading(12,
        "Student BOB NORBERT has moved to Overland Park, Kansas (KS). "
        "Update the StdCity and StdZip fields in the Student table to "
        "reflect this change, and then display the updated table using "
        "SELECT * FROM Student.");//headder
    // StdState is updated too; otherwise the row would read OVERLAND PARK, WA.
    std::unique_ptr<sql::PreparedStatement> update(connection.prepareStatement(//Framework to replace the ? with a value
        "UPDATE Student SET StdCity = 'OVERLAND PARK', StdState = 'KS', "
        "StdZip = ? WHERE StdFirstName = 'BOB' AND StdLastName = 'NORBERT'"));//Updates the respective students ZIP
    update->setString(1, newZip);   // bind the ZIP to the ? placeholder
    update->executeUpdate();        // actually run the UPDATE
    showStudentTable(connection);//Prints the final student table
}//end

// ===== Main function =====
// Prompts for one line of input.
std::string prompt(const std::string& message) {//Prompts initially for a single line
    std::cout << message << std::flush;//Outputs the message
    std::string value;//Value is a string
    if (!std::getline(std::cin, value)) {//If it is not an accepted value
        throw std::runtime_error("Input ended unexpectedly.");//throws a runtime error
    }//end if
    return value;//returns the input value
}//end

//Main function initalizes the sql connection and squentiall creates the tables and runs the 12 queries
int main() {
    try {//try statment for error handling
        const std::string host = "tcp://mysql.eecs.ku.edu:3306";//Hardcoded Host number
        const std::string username = prompt("MySQL username: ");//Prompt for username
        const std::string password = prompt("MySQL password (visible): ");//Prompr for password
        const std::string newZip = "66204-1234";//Replacment zip code for Query 12
        //Sql library mgmt that handles the Sql integration
        sql::mysql::MySQL_Driver* driver =
            sql::mysql::get_mysql_driver_instance();  // do not delete, creates an instance of the driver
        std::unique_ptr<sql::Connection> connection(//establishes the connection used in all queries
            driver->connect(host, username, password));//Connects using provided info, as strings 
        connection->setSchema(username);  // database name matches the username
        //Initalizes all of the tables
        createTables(*connection);
        //Runs the 12 queries squentially using Connection
        query1(*connection);
        query2(*connection);
        query3(*connection);
        query4(*connection);
        query5(*connection);
        query6(*connection);
        query7(*connection);
        query8(*connection);
        query9(*connection);
        query10(*connection);
        query11(*connection);
        query12(*connection, newZip);//Needs the new zip code, added additionally
        //The following are error handling for the SQL connection
    } catch (const sql::SQLException& error) {//If an SQLException error happens
        std::cerr << "\nMySQL error: " << error.what()//requests an error type
                  << " (error code " << error.getErrorCode()//requests an error number
                  << ", SQLState " << error.getSQLState() << ")\n";//requests the state of the SQL instance
        return 1;//Return state for error
    } catch (const std::exception& error) {//Other non SQL exceptions
        std::cerr << "\nError: " << error.what() << '\n';//Returns the non SQL error
        return 1;//Return state for error
    }//end try
    return 0;//run success
}//end main