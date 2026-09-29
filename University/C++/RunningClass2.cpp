#include <iostream>
#include <string>
using namespace std;

/*
    SECURELAB
    Intelligent Access Verification and Security Management System

    Course: Data Structures
    Course Code: E1CSA25479
    Micro-Project: Project 10
    COs Addressed: CO1, CO2, CO3

    Data Structures implemented manually:
    1. Array       -> researcher and zone records
    2. Stack       -> recent administrator actions
    3. Queue       -> incoming access requests (FIFO)
    4. Linked List -> access logs
    5. Searching   -> sequential and binary search
    6. Sorting     -> merge sort

    No external libraries or hardware are required.
    Authentication is simulated using ID, PIN and verification code.
*/

const int MAX_RESEARCHERS = 20;
const int MAX_ZONES = 10;
const int MAX_REQUESTS = 30;
const int MAX_ACTIONS = 20;

// ------------------------------------------------------------
// DATA RECORDS
// ------------------------------------------------------------

struct Researcher {
    string id;
    string name;
    string department;
    string pin;
    string verificationCode;
    int accessLevel;
    bool active;
};

struct Zone {
    string id;
    string name;
    int requiredLevel;
};

struct AccessRequest {
    int requestId;
    string researcherId;
    string zoneId;
    bool authenticated;
};

struct AccessLog {
    int logId;
    string researcherId;
    string zoneId;
    string result;
    string reason;
};

struct LogNode {
    AccessLog data;
    LogNode* next;
};

// ------------------------------------------------------------
// GLOBAL DATA
// ------------------------------------------------------------

// CO1 - Array
Researcher researchers[MAX_RESEARCHERS];
int researcherCount = 0;

Zone zones[MAX_ZONES];
int zoneCount = 0;

// CO1 - Stack using array
string actionStack[MAX_ACTIONS];
int stackTop = -1;

// CO2 - Queue using array
AccessRequest requestQueue[MAX_REQUESTS];
int queueFront = 0;
int queueRear = -1;
int queueCount = 0;

// CO2 - Linked List
LogNode* logHead = NULL;
int nextLogId = 1;
int nextRequestId = 1;

bool emergencyLockdown = false;

// ------------------------------------------------------------
// RESEARCHER ARRAY FUNCTIONS - CO1
// ------------------------------------------------------------

int sequentialSearchResearcher(string id);

void addResearcher(string id, string name, string department,
                   string pin, string verificationCode, int level) {

    if (researcherCount == MAX_RESEARCHERS) {
        cout << "Researcher storage is full.\n";
        return;
    }

    if (sequentialSearchResearcher(id) != -1) {
        cout << "Researcher ID already exists.\n";
        return;
    }

    if (level < 1 || level > 5) {
        cout << "Access level must be between 1 and 5.\n";
        return;
    }

    researchers[researcherCount].id = id;
    researchers[researcherCount].name = name;
    researchers[researcherCount].department = department;
    researchers[researcherCount].pin = pin;
    researchers[researcherCount].verificationCode = verificationCode;
    researchers[researcherCount].accessLevel = level;
    researchers[researcherCount].active = true;

    researcherCount++;

    cout << "Researcher added successfully.\n";
}

int sequentialSearchResearcher(string id) {
    for (int i = 0; i < researcherCount; i++) {
        if (researchers[i].id == id)
            return i;
    }
    return -1;
}

void displayResearchers() {
    cout << "\n========== RESEARCHERS ==========\n";

    for (int i = 0; i < researcherCount; i++) {
        cout << "ID: " << researchers[i].id
             << " | Name: " << researchers[i].name
             << " | Department: " << researchers[i].department
             << " | Level: " << researchers[i].accessLevel
             << " | Status: "
             << (researchers[i].active ? "ACTIVE" : "REVOKED")
             << "\n";
    }
}

// ------------------------------------------------------------
// ZONE ARRAY FUNCTIONS - CO1
// ------------------------------------------------------------

void addZone(string id, string name, int level) {

    if (zoneCount == MAX_ZONES) {
        cout << "Zone storage is full.\n";
        return;
    }

    zones[zoneCount].id = id;
    zones[zoneCount].name = name;
    zones[zoneCount].requiredLevel = level;

    zoneCount++;

    cout << "Zone added successfully.\n";
}

int searchZone(string id) {
    for (int i = 0; i < zoneCount; i++) {
        if (zones[i].id == id)
            return i;
    }
    return -1;
}

void displayZones() {
    cout << "\n========== LABORATORY ZONES ==========\n";

    for (int i = 0; i < zoneCount; i++) {
        cout << "ID: " << zones[i].id
             << " | " << zones[i].name
             << " | Required Level: "
             << zones[i].requiredLevel << "\n";
    }
}

// ------------------------------------------------------------
// STACK FUNCTIONS - CO1
// ------------------------------------------------------------

void pushAction(string action) {

    if (stackTop == MAX_ACTIONS - 1) {
        cout << "Action stack is full.\n";
        return;
    }

    stackTop++;
    actionStack[stackTop] = action;
}

void showRecentActions() {

    cout << "\n========== ADMIN ACTION STACK ==========\n";

    if (stackTop == -1) {
        cout << "No actions recorded.\n";
        return;
    }

    for (int i = stackTop; i >= 0; i--) {
        cout << actionStack[i] << "\n";
    }
}

// ------------------------------------------------------------
// QUEUE FUNCTIONS - CO2
// ------------------------------------------------------------

bool enqueueRequest(string researcherId, string zoneId, bool authenticated) {

    if (queueCount == MAX_REQUESTS) {
        cout << "Access request queue is full.\n";
        return false;
    }

    queueRear = (queueRear + 1) % MAX_REQUESTS;

    requestQueue[queueRear].requestId = nextRequestId++;
    requestQueue[queueRear].researcherId = researcherId;
    requestQueue[queueRear].zoneId = zoneId;
    requestQueue[queueRear].authenticated = authenticated;

    queueCount++;

    cout << "Request added to queue. Request ID: "
         << requestQueue[queueRear].requestId << "\n";

    return true;
}

bool dequeueRequest(AccessRequest &request) {

    if (queueCount == 0)
        return false;

    request = requestQueue[queueFront];

    queueFront = (queueFront + 1) % MAX_REQUESTS;
    queueCount--;

    return true;
}

void displayQueue() {

    cout << "\n========== ACCESS REQUEST QUEUE ==========\n";

    if (queueCount == 0) {
        cout << "Queue is empty.\n";
        return;
    }

    int index = queueFront;

    for (int i = 0; i < queueCount; i++) {
        cout << "Request ID: " << requestQueue[index].requestId
             << " | Researcher: " << requestQueue[index].researcherId
             << " | Zone: " << requestQueue[index].zoneId << "\n";

        index = (index + 1) % MAX_REQUESTS;
    }
}

// ------------------------------------------------------------
// LINKED LIST FUNCTIONS - CO2
// ------------------------------------------------------------

void addAccessLog(string researcherId, string zoneId,
                  string result, string reason) {

    LogNode* newNode = new LogNode;

    newNode->data.logId = nextLogId++;
    newNode->data.researcherId = researcherId;
    newNode->data.zoneId = zoneId;
    newNode->data.result = result;
    newNode->data.reason = reason;
    newNode->next = NULL;

    if (logHead == NULL) {
        logHead = newNode;
    }
    else {
        LogNode* current = logHead;

        while (current->next != NULL)
            current = current->next;

        current->next = newNode;
    }
}

void displayLogs() {

    cout << "\n========== ACCESS LOG ==========\n";

    if (logHead == NULL) {
        cout << "No access records available.\n";
        return;
    }

    LogNode* current = logHead;

    while (current != NULL) {

        cout << "Log ID: " << current->data.logId
             << " | Researcher: " << current->data.researcherId
             << " | Zone: " << current->data.zoneId
             << " | Result: " << current->data.result
             << " | Reason: " << current->data.reason
             << "\n";

        current = current->next;
    }
}

// ------------------------------------------------------------
// AUTHENTICATION
// ------------------------------------------------------------

bool authenticateResearcher(int index) {

    string enteredPin;
    string enteredCode;

    cout << "Enter PIN: ";
    cin >> enteredPin;

    cout << "Enter verification code: ";
    cin >> enteredCode;

    if (enteredPin == researchers[index].pin &&
        enteredCode == researchers[index].verificationCode) {

        return true;
    }

    return false;
}

// ------------------------------------------------------------
// ACCESS PROCESSING
// ------------------------------------------------------------

void processOneRequest() {

    AccessRequest request;

    if (!dequeueRequest(request)) {
        cout << "No access request is waiting.\n";
        return;
    }

    cout << "\nProcessing Request ID: "
         << request.requestId << "\n";

    int researcherIndex =
        sequentialSearchResearcher(request.researcherId);

    if (researcherIndex == -1) {

        cout << "ACCESS DENIED: Researcher not found.\n";

        addAccessLog(request.researcherId,
                     request.zoneId,
                     "DENIED",
                     "Researcher not found");

        return;
    }

    int zoneIndex = searchZone(request.zoneId);

    if (zoneIndex == -1) {

        cout << "ACCESS DENIED: Zone not found.\n";

        addAccessLog(request.researcherId,
                     request.zoneId,
                     "DENIED",
                     "Zone not found");

        return;
    }

    if (!researchers[researcherIndex].active) {

        cout << "ACCESS DENIED: Researcher access is revoked.\n";

        addAccessLog(request.researcherId,
                     request.zoneId,
                     "DENIED",
                     "Researcher access revoked");

        return;
    }

    if (emergencyLockdown) {

        cout << "ACCESS DENIED: Emergency lockdown is active.\n";

        addAccessLog(request.researcherId,
                     request.zoneId,
                     "DENIED",
                     "Emergency lockdown");

        return;
    }

    // Authentication was completed before the request entered the queue.
    if (!request.authenticated) {

        cout << "ACCESS DENIED: Request is not authenticated.\n";

        addAccessLog(request.researcherId,
                     request.zoneId,
                     "DENIED",
                     "Unauthenticated request");

        return;
    }

    cout << "Authentication already verified.\n";

    if (researchers[researcherIndex].accessLevel >=
        zones[zoneIndex].requiredLevel) {

        cout << "ACCESS GRANTED.\n";

        addAccessLog(request.researcherId,
                     request.zoneId,
                     "GRANTED",
                     "Authentication and authorization successful");
    }
    else {

        cout << "ACCESS DENIED: Insufficient access level.\n";

        addAccessLog(request.researcherId,
                     request.zoneId,
                     "DENIED",
                     "Insufficient access level");
    }
}

// ------------------------------------------------------------
// REVOCATION AND LOCKDOWN
// ------------------------------------------------------------

void revokeResearcher() {

    string id;

    cout << "Enter researcher ID: ";
    cin >> id;

    int index = sequentialSearchResearcher(id);

    if (index == -1) {
        cout << "Researcher not found.\n";
        return;
    }

    researchers[index].active = false;

    pushAction("Access revoked for researcher " + id);

    cout << "Researcher access revoked.\n";
}

void restoreResearcher() {

    string id;

    cout << "Enter researcher ID: ";
    cin >> id;

    int index = sequentialSearchResearcher(id);

    if (index == -1) {
        cout << "Researcher not found.\n";
        return;
    }

    researchers[index].active = true;

    pushAction("Access restored for researcher " + id);

    cout << "Researcher access restored.\n";
}

void enableLockdown() {

    emergencyLockdown = true;

    pushAction("Emergency lockdown ENABLED");

    cout << "Emergency lockdown enabled.\n";
}

void disableLockdown() {

    emergencyLockdown = false;

    pushAction("Emergency lockdown DISABLED");

    cout << "Emergency lockdown disabled.\n";
}

// ------------------------------------------------------------
// BINARY SEARCH - CO3
// Researcher array is sorted by ID before binary search.
// ------------------------------------------------------------

void sortResearchersById() {

    for (int i = 0; i < researcherCount - 1; i++) {

        for (int j = 0; j < researcherCount - i - 1; j++) {

            if (researchers[j].id > researchers[j + 1].id) {

                Researcher temp = researchers[j];
                researchers[j] = researchers[j + 1];
                researchers[j + 1] = temp;
            }
        }
    }
}

int binarySearchResearcher(string id) {

    int low = 0;
    int high = researcherCount - 1;

    while (low <= high) {

        int mid = (low + high) / 2;

        if (researchers[mid].id == id)
            return mid;

        if (researchers[mid].id < id)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

void binarySearchDemo() {

    sortResearchersById();

    string id;

    cout << "Enter researcher ID to search: ";
    cin >> id;

    int index = binarySearchResearcher(id);

    if (index == -1) {
        cout << "Researcher not found.\n";
    }
    else {
        cout << "Researcher found: "
             << researchers[index].name << "\n";
    }
}

// ------------------------------------------------------------
// MERGE SORT - CO3
// Sorts access logs by Log ID.
// ------------------------------------------------------------

void copyLogsToArray(AccessLog logs[], int &count) {

    count = 0;

    LogNode* current = logHead;

    while (current != NULL && count < 100) {
        logs[count] = current->data;
        count++;
        current = current->next;
    }
}

void merge(AccessLog logs[], int low, int mid, int high) {

    AccessLog temp[100];

    int i = low;
    int j = mid + 1;
    int k = low;

    while (i <= mid && j <= high) {

        if (logs[i].logId <= logs[j].logId)
            temp[k++] = logs[i++];
        else
            temp[k++] = logs[j++];
    }

    while (i <= mid)
        temp[k++] = logs[i++];

    while (j <= high)
        temp[k++] = logs[j++];

    for (int x = low; x <= high; x++)
        logs[x] = temp[x];
}

void mergeSort(AccessLog logs[], int low, int high) {

    if (low >= high)
        return;

    int mid = (low + high) / 2;

    mergeSort(logs, low, mid);
    mergeSort(logs, mid + 1, high);

    merge(logs, low, mid, high);
}

void displaySortedLogs() {

    AccessLog logs[100];
    int count;

    copyLogsToArray(logs, count);

    if (count == 0) {
        cout << "No logs available.\n";
        return;
    }

    mergeSort(logs, 0, count - 1);

    cout << "\n========== LOGS AFTER MERGE SORT ==========\n";

    for (int i = 0; i < count; i++) {

        cout << "Log ID: " << logs[i].logId
             << " | Researcher: " << logs[i].researcherId
             << " | Zone: " << logs[i].zoneId
             << " | Result: " << logs[i].result
             << " | Reason: " << logs[i].reason
             << "\n";
    }
}

// ------------------------------------------------------------
// SECURITY REPORT
// ------------------------------------------------------------

void securityReport() {

    int granted = 0;
    int denied = 0;

    LogNode* current = logHead;

    while (current != NULL) {

        if (current->data.result == "GRANTED")
            granted++;
        else
            denied++;

        current = current->next;
    }

    cout << "\n========== SECURITY REPORT ==========\n";
    cout << "Researchers        : " << researcherCount << "\n";
    cout << "Laboratory Zones   : " << zoneCount << "\n";
    cout << "Pending Requests   : " << queueCount << "\n";
    cout << "Granted Requests   : " << granted << "\n";
    cout << "Denied Requests    : " << denied << "\n";
    cout << "Lockdown Status    : "
         << (emergencyLockdown ? "ACTIVE" : "INACTIVE") << "\n";
}

// ------------------------------------------------------------
// SAMPLE DATA
// ------------------------------------------------------------

void loadSampleData() {

    addResearcher("R1024", "Aarav Shah",
                  "Biomedical Research", "1234", "5678", 4);

    addResearcher("R1050", "Meera Rao",
                  "Genetics", "2345", "6789", 3);

    addResearcher("R1102", "Karan Patel",
                  "Administration", "3456", "7890", 2);

    addResearcher("R1044", "Ananya Singh",
                  "Bio-Safety", "4567", "8901", 5);

    addZone("Z01", "Reception", 1);
    addZone("Z02", "General Laboratory", 2);
    addZone("Z03", "Research Laboratory", 3);
    addZone("Z04", "Bio-Safety Laboratory", 4);
    addZone("Z05", "Restricted Storage", 5);

    pushAction("Sample data loaded");
}

// ------------------------------------------------------------
// ADMINISTRATOR FUNCTIONS
// ------------------------------------------------------------

bool administratorLogin() {

    string id;
    string pin;
    string code;

    cout << "\n========== ADMINISTRATOR LOGIN ==========\n";
    cout << "Admin ID: ";
    cin >> id;
    cout << "Admin PIN: ";
    cin >> pin;
    cout << "Admin verification code: ";
    cin >> code;

    // Software-only administrator credentials for project demonstration.
    if (id == "ADMIN" && pin == "9999" && code == "0000") {
        cout << "Administrator login successful.\n";
        pushAction("Administrator logged in");
        return true;
    }

    cout << "Administrator login failed.\n";
    return false;
}

void manageResearcherPermission() {

    string id;
    int newLevel;

    cout << "Enter researcher ID: ";
    cin >> id;

    int index = sequentialSearchResearcher(id);

    if (index == -1) {
        cout << "Researcher not found.\n";
        return;
    }

    cout << "Current access level: "
         << researchers[index].accessLevel << "\n";
    cout << "New access level (1-5): ";
    cin >> newLevel;

    if (newLevel < 1 || newLevel > 5) {
        cout << "Invalid access level.\n";
        return;
    }

    researchers[index].accessLevel = newLevel;

    pushAction("Permission changed for researcher " + id);

    cout << "Research permission updated successfully.\n";
}

// ------------------------------------------------------------
// RESEARCHER FUNCTIONS
// ------------------------------------------------------------

bool researcherLogin(int &researcherIndex) {

    string id;

    cout << "\n========== RESEARCHER LOGIN ==========\n";
    cout << "Researcher ID: ";
    cin >> id;

    researcherIndex = sequentialSearchResearcher(id);

    if (researcherIndex == -1) {
        cout << "Researcher not found.\n";
        return false;
    }

    if (!researchers[researcherIndex].active) {
        cout << "Login denied: researcher access is revoked.\n";
        return false;
    }

    if (!authenticateResearcher(researcherIndex)) {
        cout << "Login denied: authentication failed.\n";
        return false;
    }

    cout << "Researcher login successful.\n";
    return true;
}

void submitResearcherRequest(int researcherIndex) {

    string zoneId;

    cout << "\nResearcher: " << researchers[researcherIndex].name << "\n";
    cout << "Your access level: " << researchers[researcherIndex].accessLevel << "\n";
    cout << "Enter Zone ID to request: ";
    cin >> zoneId;

    if (searchZone(zoneId) == -1) {
        cout << "Zone does not exist.\n";
        return;
    }

    if (emergencyLockdown) {
        cout << "Request cannot be submitted during emergency lockdown.\n";
        return;
    }

    if (enqueueRequest(researchers[researcherIndex].id, zoneId, true)) {
        pushAction("Access request submitted by " + researchers[researcherIndex].id);
    }
}

void researcherMenu(int researcherIndex) {

    int choice;

    do {
        cout << "\n===============================================\n";
        cout << "             RESEARCHER MENU\n";
        cout << "===============================================\n";
        cout << "1. Submit Access Request\n";
        cout << "2. View Laboratory Zones\n";
        cout << "0. Logout\n";
        cout << "===============================================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            submitResearcherRequest(researcherIndex);
            break;
        case 2:
            displayZones();
            break;
        case 0:
            cout << "Researcher logged out.\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);
}

void administratorMenu() {

    int choice;

    do {
        cout << "\n===============================================\n";
        cout << "          ADMINISTRATOR MENU\n";
        cout << "===============================================\n";
        cout << "1.  Add Researcher\n";
        cout << "2.  Manage Research Permission\n";
        cout << "3.  Display Researchers\n";
        cout << "4.  Display Laboratory Zones\n";
        cout << "5.  View Pending Access Requests\n";
        cout << "6.  Process Next Access Request\n";
        cout << "7.  Process All Access Requests\n";
        cout << "8.  Revoke Researcher Access\n";
        cout << "9.  Restore Researcher Access\n";
        cout << "10. Enable Emergency Lockdown\n";
        cout << "11. Disable Emergency Lockdown\n";
        cout << "12. View Access Logs\n";
        cout << "13. Binary Search Researcher\n";
        cout << "14. Sort Logs (Merge Sort)\n";
        cout << "15. View Admin Action Stack\n";
        cout << "16. Security Report\n";
        cout << "0.  Logout\n";
        cout << "===============================================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            string id, name, department, pin, code;
            int level;

            cout << "Researcher ID: ";
            cin >> id;
            cout << "Name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Department: ";
            getline(cin, department);
            cout << "PIN: ";
            cin >> pin;
            cout << "Verification Code: ";
            cin >> code;
            cout << "Access Level (1-5): ";
            cin >> level;

            int before = researcherCount;
            addResearcher(id, name, department, pin, code, level);
            if (researcherCount > before)
                pushAction("Researcher added: " + id);
            break;
        }
        case 2:
            manageResearcherPermission();
            break;
        case 3:
            displayResearchers();
            break;
        case 4:
            displayZones();
            break;
        case 5:
            displayQueue();
            break;
        case 6:
            processOneRequest();
            break;
        case 7:
            while (queueCount > 0)
                processOneRequest();
            break;
        case 8:
            revokeResearcher();
            break;
        case 9:
            restoreResearcher();
            break;
        case 10:
            enableLockdown();
            break;
        case 11:
            disableLockdown();
            break;
        case 12:
            displayLogs();
            break;
        case 13:
            binarySearchDemo();
            break;
        case 14:
            displaySortedLogs();
            break;
        case 15:
            showRecentActions();
            break;
        case 16:
            securityReport();
            break;
        case 0:
            cout << "Administrator logged out.\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);
}

// ------------------------------------------------------------
// MAIN ROLE MENU
// ------------------------------------------------------------

void showMainMenu() {

    cout << "\n\n";
    cout << "===============================================\n";
    cout << "       SECURELAB ACCESS VERIFICATION SYSTEM\n";
    cout << "===============================================\n";
    cout << "1. Administrator\n";
    cout << "2. Researcher\n";
    cout << "3. Exit\n";
    cout << "===============================================\n";
}

// ------------------------------------------------------------
// MAIN
// ------------------------------------------------------------

int main() {

    loadSampleData();

    int choice;

    do {

        showMainMenu();

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            if (administratorLogin())
                administratorMenu();
            break;

        case 2: {
            int researcherIndex;

            if (researcherLogin(researcherIndex))
                researcherMenu(researcherIndex);

            break;
        }

        case 3:
            cout << "Exiting SecureLab...\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 3);

    return 0;
}
