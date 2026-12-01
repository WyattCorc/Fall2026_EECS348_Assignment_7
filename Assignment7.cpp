/*
Program Name: EECS 348 Assignment 7 - Mysql table modifier
Description: This program modifies the sql tables contained in assignment7SQLtables.zip and submits queries
Inputs:File Containing SQL databases
Outputs:Modified SQL databases, based on the 12 listed changes
Collaborators: Claude
Other Sources: Claude
Author: Wyatt Corcoran
Created: 11/28/2026
Last modified:12/1/2026
Compile g++ Assignment7.cpp -o Assignment7 -lmysqlcppconn
Run: ./Assignment7.exe
*/
// The following are a list of required helper includes for accessing the MYSQL server
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>
#include <cppconn/prepared_statement.h>
#include <cppconn/resultset_metadata.h>

#include <algorithm>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

// Prints a +-----+ border line that matches the column widths.
void printBorder(const std::vector<std::size_t>& widths) {
    std::cout << '+';
    for (std::size_t width : widths) {
        std::cout << std::string(width + 2, '-') << '+';
    }
    std::cout << '\n';
}

// Prints one table row, left-aligned.
void printRow(const std::vector<std::string>& row,
              const std::vector<std::size_t>& widths) {
    std::cout << '|';
    for (std::size_t i = 0; i < row.size(); ++i) {
        std::cout << ' ' << std::left
                  << std::setw(static_cast<int>(widths[i])) << row[i] << " |";
    }
    std::cout << '\n';
}

// Prints any result set as a table, sizing each column to fit its data.
void printResultSet(sql::ResultSet& results) {
    sql::ResultSetMetaData* meta = results.getMetaData();  // owned by results
    const unsigned int columns = meta->getColumnCount();

    std::vector<std::string> headers;
    std::vector<std::size_t> widths;
    for (unsigned int c = 1; c <= columns; ++c) {
        headers.push_back(meta->getColumnLabel(c).c_str());
        widths.push_back(headers.back().size());
    }

    std::vector<std::vector<std::string> > rows;
    while (results.next()) {
        std::vector<std::string> row;
        for (unsigned int c = 1; c <= columns; ++c) {
            std::string value = "NULL";
            if (!results.isNull(c)) {
                value = results.getString(c).c_str();
            }
            widths[c - 1] = std::max(widths[c - 1], value.size());
            row.push_back(value);
        }
        rows.push_back(row);
    }

    printBorder(widths);
    printRow(headers, widths);
    printBorder(widths);
    for (const std::vector<std::string>& row : rows) {
        printRow(row, widths);
    }
    printBorder(widths);
    std::cout << "(" << rows.size() << (rows.size() == 1 ? " row)" : " rows)")
              << '\n';
}

// Prints the query number and its description.
void printHeading(int number, const std::string& description) {
    std::cout << '\n' << number << ". " << description << '\n';
}

// Runs a SELECT statement and prints its results.
void runSelect(sql::Connection& connection, const std::string& query) {
    std::unique_ptr<sql::Statement> statement(connection.createStatement());
    std::unique_ptr<sql::ResultSet> results(statement->executeQuery(query));
    printResultSet(*results);
}

// Runs a statement that returns no result set.
void runCommand(sql::Connection& connection, const std::string& command) {
    std::unique_ptr<sql::Statement> statement(connection.createStatement());
    statement->execute(command);
}

// Displays the whole Student table (used by Queries 10 and 12).
void showStudentTable(sql::Connection& connection) {
    runSelect(connection, "SELECT * FROM Student ORDER BY StdNo");
}

// ===== Framework: create and load the five tables =====
void createTables(sql::Connection& connection) {
    const char* const commands[] = {

        // Student
        "DROP TABLE IF EXISTS Student",
        "CREATE TABLE Student ("
        "  StdNo CHAR(11), "
        "  StdFirstName VARCHAR(50), "
        "  StdLastName VARCHAR(50), "
        "  StdCity VARCHAR(50), "
        "  StdState CHAR(2), "
        "  StdZip CHAR(10), "
        "  StdMajor CHAR(6), "
        "  StdClass CHAR(6), "
        "  StdGPA DECIMAL(3,2) DEFAULT 0, "
        "  PRIMARY KEY (StdNo)"
        ")",
        "INSERT INTO Student "
        "(StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) "
        "VALUES "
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
        "DROP TABLE IF EXISTS Faculty",
        "CREATE TABLE Faculty ("
        "  FacNo CHAR(11), "
        "  FacFirstName VARCHAR(30), "
        "  FacLastName VARCHAR(30), "
        "  FacCity VARCHAR(30), "
        "  FacState CHAR(2), "
        "  FacDept CHAR(10), "
        "  FacRank CHAR(4), "
        "  FacSalary DECIMAL(10,2), "
        "  FacSupervisor CHAR(11), "
        "  FacHireDate DATE, "
        "  FacZipCode CHAR(10), "
        "  PRIMARY KEY (FacNo)"
        ")",
        "INSERT INTO Faculty "
        "(FacNo, FacFirstName, FacLastName, FacCity, FacState, FacDept, FacRank, FacSalary, FacSupervisor, FacHireDate, FacZipCode) "
        "VALUES "
        "('543-21-0987', 'VICTORIA', 'EMMANUEL', 'BOTHELL', 'WA', 'MS','PROF', 120000.0, NULL, '2008-04-15', '98011-2242'),"
        "('765-43-2109', 'NICKI', 'MACON', 'BELLEVUE', 'WA', 'FIN', 'PROF', 65000.00, NULL, '2009-04-11', '98015-9945'),"
        "('654-32-1098', 'LEONARD', 'FIBON', 'SEATTLE', 'WA', 'MS', 'ASSC', 70000.00, '543-21-0987', '2006-05-01', '98121-0094'),"
        "('098-76-5432', 'LEONARD', 'VINCE', 'SEATTLE', 'WA', 'MS', 'ASST', 35000.00, '654-32-1098', '2007-04-10', '98111-9921'),"
        "('876-54-3210', 'CRISTOPHER', 'COLAN', 'SEATTLE', 'WA', 'MS', 'ASST', 40000.00, '654-32-1098', '2011-03-01', '98114-1332'),"
        "('987-65-4321', 'JULIA', 'MILLS', 'SEATTLE', 'WA', 'FIN', 'ASSC', 75000.00, '765-43-2109', '2012-03-15', '98114-9954')",

        // Course
        "DROP TABLE IF EXISTS Course",
        "CREATE TABLE Course ("
        "  CourseNo CHAR(6), "
        "  CrsDesc VARCHAR(50), "
        "  CrsUnits INTEGER, "
        "  PRIMARY KEY (CourseNo)"
        ")",
        "INSERT INTO Course "
        "(CourseNo, CrsDesc, CrsUnits) "
        "VALUES "
        "('FIN300', 'FUNDAMENTALS OF FINANCE', 4),"
        "('FIN450', 'PRINCIPLES OF INVESTMENTS', 4),"
        "('FIN480', 'CORPORATE FINANCE', 4),"
        "('IS320', 'FUNDAMENTALS OF BUSINESS PROGRAMMING', 4),"
        "('IS460', 'SYSTEMS ANALYSIS', 4),"
        "('IS470', 'BUSINESS DATA COMMUNICATIONS', 4),"
        "('IS480', 'FUNDAMENTALS OF DATABASE MANAGEMENT', 4)",

        // Offering
        "DROP TABLE IF EXISTS Offering",
        "CREATE TABLE Offering ("
        "  OfferNo INTEGER, "
        "  CourseNo CHAR(6), "
        "  OffTerm CHAR(6), "
        "  OffYear INTEGER, "
        "  OffLocation VARCHAR(30), "
        "  OffTime VARCHAR(10), "
        "  FacNo CHAR(11), "
        "  OffDays CHAR(6) DEFAULT 'MW', "
        "  PRIMARY KEY (OfferNo)"
        ")",
        "INSERT INTO Offering "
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
        "DROP TABLE IF EXISTS Enrollment",
        "CREATE TABLE Enrollment ("
        "  OfferNo INTEGER, "
        "  StdNo CHAR(11), "
        "  EnrGrade DECIMAL(3,2), "
        "  PRIMARY KEY (OfferNo, StdNo)"
        ")",
        "INSERT INTO Enrollment "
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
    };

    for (const char* command : commands) {
        runCommand(connection, command);
    }
    std::cout << "\nCreated and loaded the five tables.\n";
}

// ===== Query 1 =====
void query1(sql::Connection& connection) {
    printHeading(1,
        "Retrieve all student information for those whose major is 'IS' "
        "from the Student table.");
    runSelect(connection,
        "SELECT * FROM Student "
        "WHERE StdMajor = 'IS' "
        "ORDER BY StdNo");
}

// ===== Query 2 =====
void query2(sql::Connection& connection) {
    printHeading(2,
        "Retrieve the student numbers (StdNo) of students who have "
        "enrolled in more than two courses from the Enrollment table.");
    runSelect(connection,
        "SELECT StdNo FROM Enrollment "
        "GROUP BY StdNo "
        "HAVING COUNT(*) > 2 "
        "ORDER BY StdNo");
}

// ===== Query 3 =====
void query3(sql::Connection& connection) {
    printHeading(3,
        "List the first and last names of all professors from the "
        "Faculty table who have been employed for more than 15 years as "
        "of 2025, including those hired in 2010 or earlier.");
    runSelect(connection,
        "SELECT FacFirstName, FacLastName FROM Faculty "
        "WHERE YEAR(FacHireDate) <= 2010 "
        "ORDER BY FacLastName, FacFirstName");
}

// ===== Query 4 =====
void query4(sql::Connection& connection) {
    printHeading(4,
        "Retrieve all course numbers from the Offering table that were "
        "offered in Summer 2020.");
    runSelect(connection,
        "SELECT DISTINCT CourseNo FROM Offering "
        "WHERE OffTerm = 'SUMMER' AND OffYear = 2020 "
        "ORDER BY CourseNo");
}

// ===== Query 5 =====
void query5(sql::Connection& connection) {
    printHeading(5,
        "List the first and last names of all professors from the "
        "Faculty table who live in Zip code 98114.");
    runSelect(connection,
        "SELECT FacFirstName, FacLastName FROM Faculty "
        "WHERE FacZipCode LIKE '98114%' "
        "ORDER BY FacLastName, FacFirstName");
}

// ===== Query 6 =====
void query6(sql::Connection& connection) {
    printHeading(6,
        "Retrieve the second-highest GPA from the Student table.");
    runSelect(connection,
        "SELECT DISTINCT StdGPA AS SecondHighestGPA FROM Student "
        "ORDER BY StdGPA DESC "
        "LIMIT 1 OFFSET 1");
}

// ===== Query 7 =====
void query7(sql::Connection& connection) {
    printHeading(7,
        "Retrieve the first and last names of individuals who appear in "
        "both the Student and Faculty tables.");
    runSelect(connection,
        "SELECT DISTINCT s.StdFirstName AS FirstName, "
        "       s.StdLastName AS LastName "
        "FROM Student s "
        "INNER JOIN Faculty f "
        "    ON s.StdFirstName = f.FacFirstName "
        "   AND s.StdLastName = f.FacLastName "
        "ORDER BY LastName, FirstName");
}

// ===== Query 8 =====
void query8(sql::Connection& connection) {
    printHeading(8,
        "Retrieve the student number (StdNo), first and last names, and "
        "the number of selected courses from the Student and Enrollment "
        "tables.");
    runSelect(connection,
        "SELECT s.StdNo, s.StdFirstName, s.StdLastName, "
        "       COUNT(e.OfferNo) AS CourseCount "
        "FROM Student s "
        "LEFT JOIN Enrollment e ON s.StdNo = e.StdNo "
        "GROUP BY s.StdNo, s.StdFirstName, s.StdLastName "
        "ORDER BY s.StdNo");
}

// ===== Query 9 =====
void query9(sql::Connection& connection) {
    printHeading(9,
        "Retrieve the first and last names of professors, along with "
        "their salaries, for the top three highest-paid professors from "
        "the Faculty table.");
    runSelect(connection,
        "SELECT FacFirstName, FacLastName, FacSalary FROM Faculty "
        "ORDER BY FacSalary DESC, FacLastName, FacFirstName "
        "LIMIT 3");
}

// ===== Query 10 =====
void query10(sql::Connection& connection) {
    printHeading(10,
        "Insert a junior CS student named ALICE SMITH from TOPEKA, KS, "
        "Zip 66610-1234, with student number 888-88-8888 and a GPA of "
        "3.85 into the Student table. Then display the updated table "
        "using SELECT * FROM Student.");
    runCommand(connection,
        "INSERT INTO Student (StdNo, StdFirstName, StdLastName, StdCity, "
        "StdState, StdZip, StdMajor, StdClass, StdGPA) "
        "VALUES ('888-88-8888', 'ALICE', 'SMITH', 'TOPEKA', "
        "'KS', '66610-1234', 'CS', 'JR', 3.85)");
    showStudentTable(connection);
}

// ===== Query 11 =====
void query11(sql::Connection& connection) {
    printHeading(11,
        "Retrieve all student information from the Student table for "
        "students who do not have any enrollment records in the "
        "Enrollment table.");
    runSelect(connection,
        "SELECT * FROM Student s "
        "WHERE NOT EXISTS ("
        "    SELECT 1 FROM Enrollment e "
        "    WHERE e.StdNo = s.StdNo) "
        "ORDER BY s.StdNo");
}

// ===== Query 12 =====
void query12(sql::Connection& connection, const std::string& newZip) {
    printHeading(12,
        "Student BOB NORBERT has moved to Overland Park, Kansas (KS). "
        "Update the StdCity and StdZip fields in the Student table to "
        "reflect this change, and then display the updated table using "
        "SELECT * FROM Student.");
    // StdState is updated too; otherwise the row would read OVERLAND PARK, WA.
    std::unique_ptr<sql::PreparedStatement> update(connection.prepareStatement(
        "UPDATE Student SET StdCity = 'OVERLAND PARK', StdState = 'KS', "
        "StdZip = ? WHERE StdFirstName = 'BOB' AND StdLastName = 'NORBERT'"));
    update->setString(1, newZip);
    if (update->executeUpdate() != 1) {
        throw std::runtime_error("Query 12 expected to update exactly one row.");
    }
    showStudentTable(connection);
}

// ===== Main function =====
// Prompts for one line of input.
std::string prompt(const std::string& message) {
    std::cout << message << std::flush;
    std::string value;
    if (!std::getline(std::cin, value)) {
        throw std::runtime_error("Input ended unexpectedly.");
    }
    return value;
}

// Repeats the prompt until an accepted Overland Park ZIP code is entered.
std::string promptForZip() {
    const std::vector<std::string> allowed = {
        "66204", "66207", "66210", "66212", "66213",
        "66214", "66221", "66223", "66224"};

    std::cout << "Accepted Overland Park ZIP codes:";
    for (const std::string& zip : allowed) {
        std::cout << ' ' << zip;
    }
    std::cout << '\n';

    while (true) {
        const std::string zip = prompt("New ZIP code for BOB NORBERT: ");
        if (std::find(allowed.begin(), allowed.end(), zip) != allowed.end()) {
            return zip;
        }
        std::cout << "Please enter one of the listed ZIP codes.\n";
    }
}

int main() {
    try {
        const std::string host = "tcp://mysql.eecs.ku.edu:3306";
        const std::string username = prompt("MySQL username: ");
        // Note: the password is visible while typing (standard C++ cannot hide it).
        const std::string password = prompt("MySQL password (visible): ");
        const std::string newZip = promptForZip();

        sql::mysql::MySQL_Driver* driver =
            sql::mysql::get_mysql_driver_instance();  // do not delete
        std::unique_ptr<sql::Connection> connection(
            driver->connect(host, username, password));
        connection->setSchema(username);  // database name matches the username

        createTables(*connection);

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
        query12(*connection, newZip);
    } catch (const sql::SQLException& error) {
        std::cerr << "\nMySQL error: " << error.what()
                  << " (error code " << error.getErrorCode()
                  << ", SQLState " << error.getSQLState() << ")\n";
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "\nError: " << error.what() << '\n';
        return 1;
    }
    return 0;
}