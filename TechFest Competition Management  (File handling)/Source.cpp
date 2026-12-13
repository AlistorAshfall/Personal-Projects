/*#include <iostream>
#include <fstream>

using namespace std;

const int MAX_EVENTS = 10;
const int MAX_PARTICIPANTS = 300;
const int MAX_SCORES = 100;
const int MAX_STRING_LENGTH = 50;

// Global 2D arrays for data storage
char eventNames[MAX_EVENTS][MAX_STRING_LENGTH];
char eventTypes[MAX_EVENTS][MAX_STRING_LENGTH];
char eventDates[MAX_EVENTS][MAX_STRING_LENGTH];
char eventTimes[MAX_EVENTS][MAX_STRING_LENGTH];
int eventParticipantCounts[MAX_EVENTS];

char participantNames[MAX_PARTICIPANTS][MAX_STRING_LENGTH];
char participantRolls[MAX_PARTICIPANTS][MAX_STRING_LENGTH];
char participantDepts[MAX_PARTICIPANTS][MAX_STRING_LENGTH];
char participantContacts[MAX_PARTICIPANTS][MAX_STRING_LENGTH];
char participantEvents[MAX_PARTICIPANTS][MAX_STRING_LENGTH];
char participantIDs[MAX_PARTICIPANTS][MAX_STRING_LENGTH];

int scoreParticipantIndices[MAX_SCORES];
int scoreEventIndices[MAX_SCORES];
int scoreValues[MAX_SCORES];

char resultEvents[MAX_EVENTS * 3][MAX_STRING_LENGTH];
char resultWinnerNames[MAX_EVENTS * 3][MAX_STRING_LENGTH];
char resultWinnerRolls[MAX_EVENTS * 3][MAX_STRING_LENGTH];
int resultPositions[MAX_EVENTS * 3];
int resultScores[MAX_EVENTS * 3];

// Global counters
int eventCount = 0;
int participantCount = 0;
int scoreCount = 0;
int resultCount = 0;

// Function declarations
void saveEventsToFile();
void saveParticipantsToFile();
void loadEventsFromFile();
void loadParticipantsFromFile();
void showMainMenu();
void showAdminMenu();
void showParticipantMenu();
void viewEventStatistics();
void viewMyRegistration();
void displayEvents();
void displayParticipants();
void addEvent();
void registerParticipant();
bool authenticateAdmin();
void adminPanel();
void participantPanel();

// User-defined string functions
int stringLength(const char* str)
{
	int len = 0;
	while (str[len] != '\0')
	{
		len++;
	}
	return len;
}

void stringCopy(char* dest, const char* src)
{
	int i = 0;
	while (src[i] != '\0')
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
}

bool stringCompare(const char* str1, const char* str2)
{
	int i = 0;
	while (str1[i] != '\0' && str2[i] != '\0')
	{
		if (str1[i] != str2[i]) {
			return false;
		}
		i++;
	}
	return str1[i] == str2[i];
}

void stringConcatenate(char* dest, const char* src)
{
	int destLen = stringLength(dest);
	int i = 0;
	while (src[i] != '\0') {
		dest[destLen + i] = src[i];
		i++;
	}
	dest[destLen + i] = '\0';
}

void intToString(int num, char* str)
{
	if (num == 0) {
		str[0] = '0';
		str[1] = '\0';
		return;
	}

	int temp = num;
	int digits = 0;
	while (temp > 0)
	{
		temp = temp / 10;
		digits++;
	}

	str[digits] = '\0';
	for (int i = digits - 1; i >= 0; i--)
	{
		str[i] = '0' + (num % 10);
		num = num / 10;
	}
}

int StringToInt(const char* str)
{
	int result = 0;
	int i = 0;
	while (str[i] != '\0')
	{
		if (str[i] >= '0' && str[i] <= '9')
		{
			result = result * 10 + (str[i] - '0');
		}
		i++;
	}
	return result;
}

void clearString(char* str)
{
	for (int i = 0; i < MAX_STRING_LENGTH; i++)
	{
		str[i] = '\0';
	}
}

void initializeArrays()
{
	for (int i = 0; i < MAX_EVENTS; i++)
	{
		clearString(eventNames[i]);
		clearString(eventTypes[i]);
		clearString(eventDates[i]);
		clearString(eventTimes[i]);
		eventParticipantCounts[i] = 0;
	}

	for (int i = 0; i < MAX_PARTICIPANTS; i++)
	{
		clearString(participantNames[i]);
		clearString(participantRolls[i]);
		clearString(participantDepts[i]);
		clearString(participantContacts[i]);
		clearString(participantEvents[i]);
		clearString(participantIDs[i]);
	}

	for (int i = 0; i < MAX_SCORES; i++)
	{
		scoreParticipantIndices[i] = -1;
		scoreEventIndices[i] = -1;
		scoreValues[i] = -1;
	}

	for (int i = 0; i < MAX_EVENTS * 3; i++)
	{
		clearString(resultEvents[i]);
		clearString(resultWinnerNames[i]);
		clearString(resultWinnerRolls[i]);
		resultPositions[i] = 0;
		resultScores[i] = 0;
	}
}

bool checkTimeClash(const char* timeSlot, const char* date)
{
	for (int i = 0; i < eventCount; i++)
	{
		if (stringCompare(eventDates[i], date) && stringCompare(eventTimes[i], timeSlot))
		{
			return true;
		}
	}
	return false;
}

bool findEvent(const char* eventName)
{
	for (int i = 0; i < eventCount; i++)
	{
		if (stringCompare(eventNames[i], eventName))
		{
			return true;
		}
	}
	return false;
}

int findEventIndex(const char* eventName)
{
	for (int i = 0; i < eventCount; i++)
	{
		if (stringCompare(eventNames[i], eventName))
		{
			return i;
		}
	}
	return -1;
}

bool checkDuplicateRoll(const char* rollNumber)
{
	for (int i = 0; i < participantCount; i++)
	{
		if (stringCompare(participantRolls[i], rollNumber))
		{
			return true;
		}
	}
	return false;
}

int getEventParticipantCount(const char* eventName)
{
	int count = 0;
	for (int i = 0; i < participantCount; i++)
	{
		if (stringCompare(participantEvents[i], eventName))
		{
			count++;
		}
	}
	return count;
}

bool checkParticipantTimeClash(const char* rollNumber, const char* eventName)
{
	char eventTime[MAX_STRING_LENGTH];
	char eventDate[MAX_STRING_LENGTH];

	int eventIndex = findEventIndex(eventName);
	if (eventIndex == -1) return false;

	stringCopy(eventTime, eventTimes[eventIndex]);
	stringCopy(eventDate, eventDates[eventIndex]);

	for (int i = 0; i < participantCount; i++)
	{
		if (stringCompare(participantRolls[i], rollNumber))
		{
			int participantEventIndex = findEventIndex(participantEvents[i]);
			if (participantEventIndex != -1)
			{
				if (stringCompare(eventTimes[participantEventIndex], eventTime) &&
					stringCompare(eventDates[participantEventIndex], eventDate)) {
					return true;
				}
			}
		}
	}
	return false;
}

void generateParticipationId(char* participationId, const char* eventName)
{
	stringCopy(participationId, "TECHFEST-2025-");
	int eventIndex = findEventIndex(eventName);
	char eventNum[10];
	intToString(eventIndex + 1, eventNum);

	if (eventIndex < 9)
	{
		stringConcatenate(participationId, "00");
	}
	else if (eventIndex < 99)
	{
		stringConcatenate(participationId, "0");
	}
	stringConcatenate(participationId, eventNum);
}

void saveEventsToFile()
{
	ofstream file("events.txt");
	if (file.is_open()) {
		file << eventCount << endl;
		for (int i = 0; i < eventCount; i++)
		{
			file << eventNames[i] << "|" << eventTypes[i] << "|"
				<< eventDates[i] << "|" << eventTimes[i] << "|"
				<< eventParticipantCounts[i] << endl;
		}
		file.close();
	}
}

void saveParticipantsToFile()
{
	ofstream file("participants.txt");
	if (file.is_open()) {
		file << participantCount << endl;
		for (int i = 0; i < participantCount; i++)
		{
			file << participantNames[i] << "|" << participantRolls[i] << "|"
				<< participantDepts[i] << "|" << participantContacts[i] << "|"
				<< participantEvents[i] << "|" << participantIDs[i] << endl;
		}
		file.close();
	}
}

void loadEventsFromFile()
{
	ifstream file("events.txt");
	if (file.is_open())
	{
		file >> eventCount;
		file.ignore();

		// Reset eventCount to 0 and rebuild from file
		int fileEventCount = eventCount;
		eventCount = 0;

		for (int i = 0; i < fileEventCount; i++)
		{
			char line[MAX_STRING_LENGTH * 5];
			file.getline(line, MAX_STRING_LENGTH * 5);

			// Parse the line: name|type|date|time|participantCount
			if (stringLength(line) > 0)
			{
				char* token = line;
				int fieldIndex = 0;
				int tokenStart = 0;

				for (int j = 0; j <= stringLength(line); j++)
				{
					if (line[j] == '|' || line[j] == '\0')
					{
						char field[MAX_STRING_LENGTH];
						int fieldLen = j - tokenStart;
						for (int k = 0; k < fieldLen; k++)
						{
							field[k] = line[tokenStart + k];
						}
						field[fieldLen] = '\0';

						switch (fieldIndex)
						{
						case 0: stringCopy(eventNames[eventCount], field); break;
						case 1: stringCopy(eventTypes[eventCount], field); break;
						case 2: stringCopy(eventDates[eventCount], field); break;
						case 3: stringCopy(eventTimes[eventCount], field); break;
						case 4: eventParticipantCounts[eventCount] = StringToInt(field); break;
						}

						fieldIndex++;
						tokenStart = j + 1;
					}
				}
				eventCount++;
			}
		}
		file.close();
	}
}

void loadParticipantsFromFile()
{
	ifstream file("participants.txt");
	if (file.is_open())
	{
		file >> participantCount;
		file.ignore();

		// Reset participantCount to 0 and rebuild from file
		int fileParticipantCount = participantCount;
		participantCount = 0;

		for (int i = 0; i < fileParticipantCount; i++)
		{
			char line[MAX_STRING_LENGTH * 6];
			file.getline(line, MAX_STRING_LENGTH * 6);

			// Parse the line: name|roll|dept|contact|event|id
			if (stringLength(line) > 0)
			{
				char* token = line;
				int fieldIndex = 0;
				int tokenStart = 0;

				for (int j = 0; j <= stringLength(line); j++)
				{
					if (line[j] == '|' || line[j] == '\0')
					{
						char field[MAX_STRING_LENGTH];
						int fieldLen = j - tokenStart;
						for (int k = 0; k < fieldLen; k++)
						{
							field[k] = line[tokenStart + k];
						}
						field[fieldLen] = '\0';

						switch (fieldIndex)
						{
						case 0: stringCopy(participantNames[participantCount], field); break;
						case 1: stringCopy(participantRolls[participantCount], field); break;
						case 2: stringCopy(participantDepts[participantCount], field); break;
						case 3: stringCopy(participantContacts[participantCount], field); break;
						case 4: stringCopy(participantEvents[participantCount], field); break;
						case 5: stringCopy(participantIDs[participantCount], field); break;
						}

						fieldIndex++;
						tokenStart = j + 1;
					}
				}
				participantCount++;
			}
		}
		file.close();
	}
}

// ADDED: Missing function definition
void viewEventStatistics()
{
	if (eventCount == 0)
	{
		cout << "No events found!" << endl;
		return;
	}

	cout << "\n=== EVENT STATISTICS ===" << endl;
	cout << "Total Events: " << eventCount << endl;
	cout << "Total Participants: " << participantCount << endl;
	cout << "\nEvent-wise Statistics:" << endl;
	cout << "----------------------------------------" << endl;

	for (int i = 0; i < eventCount; i++)
	{
		int participantsInEvent = getEventParticipantCount(eventNames[i]);
		cout << "Event: " << eventNames[i] << endl;
		cout << "Type: " << eventTypes[i] << endl;
		cout << "Date: " << eventDates[i] << endl;
		cout << "Time: " << eventTimes[i] << endl;
		cout << "Registered Participants: " << participantsInEvent << "/30" << endl;

		if (participantsInEvent == 30)
		{
			cout << "Status: FULL" << endl;
		}
		else if (participantsInEvent >= 20)
		{
			cout << "Status: Nearly Full" << endl;
		}
		else if (participantsInEvent >= 10)
		{
			cout << "Status: Moderate Registration" << endl;
		}
		else
		{
			cout << "Status: Low Registration" << endl;
		}

		cout << "----------------------------------------" << endl;
	}

	// Department-wise statistics
	cout << "\nDepartment-wise Participation:" << endl;
	cout << "----------------------------------------" << endl;

	char departments[50][MAX_STRING_LENGTH];
	int deptCounts[50];
	int deptCount = 0;

	// Count participants by department
	for (int i = 0; i < participantCount; i++)
	{
		bool found = false;
		for (int j = 0; j < deptCount; j++)
		{
			if (stringCompare(departments[j], participantDepts[i])) {
				deptCounts[j]++;
				found = true;
				break;
			}
		}
		if (!found && deptCount < 50)
		{
			stringCopy(departments[deptCount], participantDepts[i]);
			deptCounts[deptCount] = 1;
			deptCount++;
		}
	}

	for (int i = 0; i < deptCount; i++)
	{
		cout << departments[i] << ": " << deptCounts[i] << " participants" << endl;
	}
}

void addEvent() {
	if (eventCount >= MAX_EVENTS)
	{
		cout << "Maximum events limit reached!" << endl;
		return;
	}

	char eventName[MAX_STRING_LENGTH];
	char eventType[MAX_STRING_LENGTH];
	char eventDate[MAX_STRING_LENGTH];
	char eventTime[MAX_STRING_LENGTH];

	cout << "Enter Event Name: ";
	cin.ignore();
	cin.getline(eventName, MAX_STRING_LENGTH);
	if (stringLength(eventName) == 0)
	{
		cout << "Invalid input! Event name cannot be empty." << endl;
		cout << "Enter Event Name: ";
		cin.getline(eventName, MAX_STRING_LENGTH);
	}

	cout << "Enter Event Type: ";
	cin.getline(eventType, MAX_STRING_LENGTH);
	if (stringLength(eventType) == 0)
	{
		cout << "Invalid input! Event type cannot be empty." << endl;
		cout << "Enter Event Type: ";
		cin.getline(eventType, MAX_STRING_LENGTH);
	}

	cout << "Enter Date (DD-MM-YYYY): ";
	cin.getline(eventDate, MAX_STRING_LENGTH);
	if (stringLength(eventDate) == 0)
	{
		cout << "Invalid input! Date cannot be empty." << endl;
		cout << "Enter Date (DD-MM-YYYY): ";
		cin.getline(eventDate, MAX_STRING_LENGTH);
	}

	cout << "Enter Time Slot (HH:MM AM/PM): ";
	cin.getline(eventTime, MAX_STRING_LENGTH);
	if (stringLength(eventTime) == 0)
	{
		cout << "Invalid input! Time slot cannot be empty." << endl;
		cout << "Enter Time Slot (HH:MM AM/PM): ";
		cin.getline(eventTime, MAX_STRING_LENGTH);
	}

	if (checkTimeClash(eventTime, eventDate))
	{
		cout << "Error: Time clash detected with existing event!" << endl;
		return;
	}

	stringCopy(eventNames[eventCount], eventName);
	stringCopy(eventTypes[eventCount], eventType);
	stringCopy(eventDates[eventCount], eventDate);
	stringCopy(eventTimes[eventCount], eventTime);
	eventParticipantCounts[eventCount] = 0;

	eventCount++;
	cout << "Event Added Successfully!" << endl;
	saveEventsToFile();
}

void registerParticipant()
{
	if (participantCount >= MAX_PARTICIPANTS)
	{
		cout << "Maximum participants limit reached!" << endl;
		return;
	}

	char name[MAX_STRING_LENGTH];
	char rollNumber[MAX_STRING_LENGTH];
	char department[MAX_STRING_LENGTH];
	char contact[MAX_STRING_LENGTH];
	char eventName[MAX_STRING_LENGTH];
	char participationId[MAX_STRING_LENGTH];

	cout << "Enter Name: ";
	cin.ignore();
	cin.getline(name, MAX_STRING_LENGTH);
	if (stringLength(name) == 0)
	{
		cout << "Invalid input! Name cannot be empty." << endl;
		cout << "Enter Name: ";
		cin.getline(name, MAX_STRING_LENGTH);
	}

	cout << "Enter Roll Number: ";
	cin.getline(rollNumber, MAX_STRING_LENGTH);
	if (stringLength(rollNumber) == 0)
	{
		cout << "Invalid input! Roll number cannot be empty." << endl;
		cout << "Enter Roll Number: ";
		cin.getline(rollNumber, MAX_STRING_LENGTH);
	}

	if (checkDuplicateRoll(rollNumber))
	{
		cout << "Error: Duplicate Roll Number!" << endl;
		return;
	}

	cout << "Enter Department: ";
	cin.getline(department, MAX_STRING_LENGTH);
	if (stringLength(department) == 0)
	{
		cout << "Invalid input! Department cannot be empty." << endl;
		cout << "Enter Department: ";
		cin.getline(department, MAX_STRING_LENGTH);
	}

	cout << "Enter Contact: ";
	cin.getline(contact, MAX_STRING_LENGTH);
	if (stringLength(contact) == 0)
	{
		cout << "Invalid input! Contact cannot be empty." << endl;
		cout << "Enter Contact: ";
		cin.getline(contact, MAX_STRING_LENGTH);
	}

	cout << "Enter Event Name: ";
	cin.getline(eventName, MAX_STRING_LENGTH);
	if (stringLength(eventName) == 0)
	{
		cout << "Invalid input! Event name cannot be empty." << endl;
		cout << "Enter Event Name: ";
		cin.getline(eventName, MAX_STRING_LENGTH);
	}

	if (!findEvent(eventName))
	{
		cout << "Error: Event not found!" << endl;
		return;
	}

	if (getEventParticipantCount(eventName) >= 30)
	{
		cout << "Error: Event is full! Maximum 30 participants allowed." << endl;
		return;
	}

	if (checkParticipantTimeClash(rollNumber, eventName))
	{
		cout << "Error: Time clash with another event you're registered for!" << endl;
		return;
	}

	generateParticipationId(participationId, eventName);

	stringCopy(participantNames[participantCount], name);
	stringCopy(participantRolls[participantCount], rollNumber);
	stringCopy(participantDepts[participantCount], department);
	stringCopy(participantContacts[participantCount], contact);
	stringCopy(participantEvents[participantCount], eventName);
	stringCopy(participantIDs[participantCount], participationId);

	participantCount++;

	int eventIndex = findEventIndex(eventName);
	if (eventIndex != -1)
	{
		eventParticipantCounts[eventIndex]++;
	}

	cout << "Participant registered successfully!" << endl;
	cout << "Participation ID: " << participationId << endl;
	saveParticipantsToFile();
}

void displayEvents()
{
	if (eventCount == 0)
	{
		cout << "No events found!" << endl;
		return;
	}

	cout << "\n=== EVENTS LIST ===" << endl;
	for (int i = 0; i < eventCount; i++)
	{
		cout << "Event " << (i + 1) << ":" << endl;
		cout << "Name: " << eventNames[i] << endl;
		cout << "Type: " << eventTypes[i] << endl;
		cout << "Date: " << eventDates[i] << endl;
		cout << "Time: " << eventTimes[i] << endl;
		cout << "Participants: " << eventParticipantCounts[i] << endl;
		cout << "-------------------" << endl;
	}
}

void viewMyRegistration()
{
	if (participantCount == 0)
	{
		cout << "No participants registered yet!" << endl;
		return;
	}

	char rollNumber[MAX_STRING_LENGTH];
	cout << "Enter your Roll Number: ";
	cin.ignore();
	cin.getline(rollNumber, MAX_STRING_LENGTH);
	if (stringLength(rollNumber) == 0)
	{
		cout << "Invalid input! Roll number cannot be empty." << endl;
		cout << "Enter your Roll Number: ";
		cin.getline(rollNumber, MAX_STRING_LENGTH);
	}

	bool found = false;
	cout << "\n=== YOUR REGISTRATION DETAILS ===" << endl;

	for (int i = 0; i < participantCount; i++)
	{
		if (stringCompare(participantRolls[i], rollNumber))
		{
			cout << "Name: " << participantNames[i] << endl;
			cout << "Roll Number: " << participantRolls[i] << endl;
			cout << "Department: " << participantDepts[i] << endl;
			cout << "Contact: " << participantContacts[i] << endl;
			cout << "Registered Event: " << participantEvents[i] << endl;
			cout << "Participation ID: " << participantIDs[i] << endl;
			found = true;
		}
	}

	if (!found)
	{
		cout << "No registration found for roll number: " << rollNumber << endl;
	}
}

void displayParticipants()
{
	if (participantCount == 0)
	{
		cout << "No participants found!" << endl;
		return;
	}

	cout << "\n=== PARTICIPANTS LIST ===" << endl;
	for (int i = 0; i < participantCount; i++)
	{
		cout << "Participant " << (i + 1) << ":" << endl;
		cout << "Name: " << participantNames[i] << endl;
		cout << "Roll: " << participantRolls[i] << endl;
		cout << "Department: " << participantDepts[i] << endl;
		cout << "Contact: " << participantContacts[i] << endl;
		cout << "Event: " << participantEvents[i] << endl;
		cout << "ID: " << participantIDs[i] << endl;
		cout << "-------------------" << endl;
	}
}

void adminPanel()
{
	int choice;

	do {
		showAdminMenu();
		cin >> choice;
		if (cin.fail())
		{
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Invalid input! Please enter a number." << endl;
			continue;
		}

		switch (choice)
		{
		case 1:
			addEvent();
			break;
		case 2:
			displayEvents();
			break;
		case 3:
			displayParticipants();
			break;
		case 4:
			viewEventStatistics();
			break;
		case 5:
			cout << "Returning to main menu..." << endl;
			break;
		default:
			cout << "Invalid choice! Please try again." << endl;
		}
	} while (choice != 5);
}

void participantPanel()
{
	int choice;

	do {
		showParticipantMenu();
		cin >> choice;
		if (cin.fail())
		{
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Invalid input! Please enter a number." << endl;
			continue;
		}

		switch (choice)
		{
		case 1:
			displayEvents();
			break;
		case 2:
			registerParticipant();
			break;
		case 3:
			viewMyRegistration();
			break;
		case 4:
			cout << "Returning to main menu..." << endl;
			break;
		default:
			cout << "Invalid choice! Please try again." << endl;
		}
	} while (choice != 4);
}

bool authenticateAdmin()
{
	const char adminPassword[] = "admin123";
	char inputPassword[MAX_STRING_LENGTH];

	cout << "Enter Admin Password: ";
	cin.ignore();
	cin.getline(inputPassword, MAX_STRING_LENGTH);
	if (stringLength(inputPassword) == 0) {
		cout << "Invalid input! Password cannot be empty." << endl;
		cout << "Enter Admin Password: ";
		cin.getline(inputPassword, MAX_STRING_LENGTH);
	}

	return stringCompare(inputPassword, adminPassword);
}

void showMainMenu()
{
	cout << "\n======================================" << endl;
	cout << "    WELCOME TO EVENT MANAGEMENT SYSTEM" << endl;
	cout << "======================================" << endl;
	cout << "Please select your role:" << endl;
	cout << "A - Admin" << endl;
	cout << "P - Participant" << endl;
	cout << "E - Exit" << endl;
	cout << "Enter your choice (A/P/E): ";
}

void showAdminMenu()
{
	cout << "\n=== ADMIN PANEL ===" << endl;
	cout << "1. Add Event" << endl;
	cout << "2. Display All Events" << endl;
	cout << "3. Display All Participants" << endl;
	cout << "4. View Event Statistics" << endl;
	cout << "5. Back to Main Menu" << endl;
	cout << "Enter your choice: ";
}

void showParticipantMenu()
{
	cout << "\n=== PARTICIPANT PANEL ===" << endl;
	cout << "1. View Available Events" << endl;
	cout << "2. Register for Event" << endl;
	cout << "3. View My Registration" << endl;
	cout << "4. Back to Main Menu" << endl;
	cout << "Enter your choice: ";
}

int main()
{
	initializeArrays();
	loadEventsFromFile();
	loadParticipantsFromFile();

	char userRole;

	do {
		showMainMenu();
		cin >> userRole;
		if (cin.fail())
		{
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Invalid input! Please enter A, P, or E." << endl;
			continue;
		}

		switch (userRole)
		{
		case 'A':
		case 'a':
			cout << "\n=== ADMIN LOGIN ===" << endl;
			if (authenticateAdmin())
			{
				cout << "Login successful! Welcome Admin." << endl;
				adminPanel();
			}
			else
			{
				cout << "Invalid password! Access denied." << endl;
			}
			break;

		case 'P':
		case 'p':
			cout << "\n=== PARTICIPANT PORTAL ===" << endl;
			cout << "Welcome Participant!" << endl;
			participantPanel();
			break;

		case 'E':
		case 'e':
			cout << "Thank you for using Event Management System!" << endl;
			cout << "Exiting program..." << endl;
			break;

		default:
			cout << "Invalid choice! Please select A for Admin, P for Participant, or E to Exit." << endl;
		}
	} while (userRole != 'E' && userRole != 'e');

	return 0;
}*/