// Members: Tooba Jabeen Savul      Amina Faisal      Zaianb Husnain
#include<iostream>
#include<fstream>
#include<string>
using namespace std;
const int SIZE = 100;
class Transaction
{
private:
    int transactionID;
    double transactionAmount;
    string transactionName;
public:
    Transaction() {
        transactionID = 0;
        transactionAmount = 0;
        transactionName = "";
    }
    Transaction(int id, double amount, string name) {
        transactionID = id;
        transactionAmount = amount;
        transactionName = name;
    }
    virtual ~Transaction() {
    }
    int getTransactionID() {
        return transactionID;
    }
    double getTransactionAmount() {
        return transactionAmount;
    }
    string getTransactionName() {
        return transactionName;
    }
    virtual void showRecord() {
        cout << "ID: " << transactionID
            << " | Amount: " << transactionAmount
            << " | Name: " << transactionName << endl;
    }
};
void displayTransaction(Transaction* record)
{ record->showRecord(); }
// Zainab
class BankTransaction :public Transaction
{
public:
    BankTransaction() :Transaction()
    {
    }
    BankTransaction(int id, double amount, string name) :Transaction(id, amount, name)
    {
    }
    void showRecord()
    {
        cout << "[BANK] ";
        Transaction::showRecord();
    }
};
class BankRecords
{
private:
    BankTransaction bankRecords[SIZE];
    int totalTransactions;
public:
    BankRecords()
    {
        totalTransactions = 0;
    }
    ~BankRecords()
    {
    }
    void addRecord(int id, double amount, string name)
    {
        if (totalTransactions >= SIZE)
        {
            cout << "Bank records are full" << endl;
            return;
        }
        bankRecords[totalTransactions] = BankTransaction(id, amount, name);
        totalTransactions++;
        cout << "Bank record added successfully" << endl;
    }
    void showRecords()
    {
        if (totalTransactions == 0)
        {
            cout << "No bank records available" << endl;
            return;
        }
        cout << "\n----- BANK RECORDS -----\n";
        for (int i = 0; i < totalTransactions; i++)
        {
            displayTransaction(&bankRecords[i]);
        }
    }
    int findTransaction(int transactionID)
    {
        for (int i = 0; i < totalTransactions; i++)
        {
            if (bankRecords[i].getTransactionID() == transactionID)
            {
                return i;
            }
        }
        return -1;
    }
    BankTransaction getRecordAtPosition(int position)
    {
        return bankRecords[position];
    }
    int getTotalTransactions()
    {
        return totalTransactions;
    }
    void saveRecords()
    {
        ofstream file("BankRecords.txt");
        if (!file)
        {
            cout << "Unable to open bank file" << endl;
            return;
        }
        for (int i = 0; i < totalTransactions; i++)
        {
            file << bankRecords[i].getTransactionID() << " " << bankRecords[i].getTransactionAmount() << " " << bankRecords[i].getTransactionName() << endl;
        }
        file.close();
        cout << "Bank records saved successfully" << endl;
    }
    void loadRecords()
    {
        ifstream file("BankRecords.txt");
        if (!file)
        {
            cout << "Bank file not found" << endl;
            return;
        }
        totalTransactions = 0;
        int transactionID;
        double transactionAmount;
        string transactionName;
        while (file >> transactionID >> transactionAmount >> transactionName)
        {
            if (totalTransactions < SIZE)
            {
                bankRecords[totalTransactions] = BankTransaction(transactionID, transactionAmount,transactionName);
                totalTransactions++;
            }
        }
        file.close();
        cout << "Bank records loaded successfully" << endl;
    }
};
//Amina
class BusinessTransaction : public Transaction {
public:
    BusinessTransaction() : Transaction() {
    }

    BusinessTransaction(int id, double amount, string name) : Transaction(id, amount, name) {
    }
    void showRecord() {
        cout << "[BUSINESS] ";
        Transaction::showRecord();
    }
};
class BusinessRecords {
public:
    struct Node {
        BusinessTransaction businessRecord;
        Node* next;
        Node(BusinessTransaction record) {
            businessRecord = record;
            next = NULL;
        }
    };
private:
    Node* firstNode;
public:
    BusinessRecords() {
        firstNode = NULL;
    }
    ~BusinessRecords() {
        clearRecords();
    }
    void addRecord(int id, double amount, string name) {
        BusinessTransaction record(id, amount, name);

        Node* newNode = new Node(record);
        if (firstNode == NULL) {
            firstNode = newNode;
        }
        else {
            Node* currentNode = firstNode;
            while (currentNode->next != NULL) {
                currentNode = currentNode->next;
            }
            currentNode->next = newNode;
        }
        cout << "Business record added successfully.\n";
    }
    void showRecords() {
        if (firstNode == NULL) {
            cout << "No business records available.\n";
            return;
        }
        cout << "\n----- BUSINESS RECORDS -----\n";

        Node* currentNode = firstNode;
        while (currentNode != NULL) {
            displayTransaction(&currentNode->businessRecord);
            currentNode = currentNode->next;
        }
    }
    Node* getFirstNode() {
        return firstNode;
    }
    int findTransaction(int transactionID) {
        Node* currentNode = firstNode;
        int position = 0;
        while (currentNode != NULL) {
            if (currentNode->businessRecord.getTransactionID() == transactionID) {
                return position;
            }
            currentNode = currentNode->next;
            position++;
        }

        return -1;
    }
    BusinessTransaction getRecordAtPosition(int position) {
        Node* currentNode = firstNode;
        int currentPosition = 0;
        while (currentNode != NULL) {
            if (currentPosition == position) {
                return currentNode->businessRecord;
            }
            currentNode = currentNode->next;
            currentPosition++;
        }

        return BusinessTransaction();
    }
    void removeRecord(int transactionID) {
        if (firstNode == NULL) {
            cout << "Business records are empty.\n";
            return;
        }
        if (firstNode->businessRecord.getTransactionID() == transactionID)
        {
            Node* deleteNode = firstNode;
            firstNode = firstNode->next;
            delete deleteNode;
            cout << "Business record deleted.\n";
            return;
        }
        Node* currentNode = firstNode;
        while (currentNode->next != NULL) {
            if (currentNode->next->businessRecord.getTransactionID() == transactionID) {
                Node* deleteNode = currentNode->next;
                currentNode->next = deleteNode->next;
                delete deleteNode;
                cout << "Business record deleted.\n";
                return;
            }
            currentNode = currentNode->next;
        }
        cout << "Transaction not found.\n";
    }
    void clearRecords() {
        Node* currentNode = firstNode;
        while (currentNode != NULL) {
            Node* deleteNode = currentNode;
            currentNode = currentNode->next;
            delete deleteNode;
        }
        firstNode = NULL;
    }
    void saveRecords() {
        ofstream file("BusinessRecords.txt");
        if (!file) {
            cout << "Unable to open business file.\n";
            return;
        }
        Node* currentNode = firstNode;
        while (currentNode != NULL) {
            file << currentNode->businessRecord.getTransactionID() << " " << currentNode->businessRecord.getTransactionAmount() << " " << currentNode->businessRecord.getTransactionName() << endl;
            currentNode = currentNode->next;
        }
        file.close();
        cout << "Business records saved successfully.\n";
    }
    void loadRecords() {
        ifstream file("BusinessRecords.txt");
        if (!file) {
            cout << "Business file not found.\n";
            return;
        }
        clearRecords();
        int transactionID;
        double transactionAmount;
        string transactionName;
        while (file >> transactionID >> transactionAmount >> transactionName) {
            addRecord(transactionID,
                transactionAmount,
                transactionName);
        }
        file.close();
        cout << "Business records loaded successfully.\n";
    }
};
// Tooba
struct ReportSummary
{
    int matchedCount;
    int mismatchedCount;
    int missingFromBusiness;
    int missingFromBank;
    int duplicateCount;
    ReportSummary()
    {
        matchedCount = 0;
        mismatchedCount = 0;
        missingFromBusiness = 0;
        missingFromBank = 0;
        duplicateCount = 0;
    }
};
class Reconciliation
{
private:
    BankRecords* bankRecords;
    BusinessRecords* businessRecords;
public:
    Reconciliation(BankRecords* bank, BusinessRecords* business)
    {
        bankRecords = bank;
        businessRecords = business;
    }
    ReportSummary compareRecords()
    {
        ReportSummary reportData;
        for (int i = 0; i < bankRecords->getTotalTransactions(); i++)
        {
            int transactionID =
                bankRecords->getRecordAtPosition(i).getTransactionID();
            for (int j = 0; j < i; j++)
            {
                if (bankRecords->getRecordAtPosition(j).getTransactionID() == transactionID)
                {
                    reportData.duplicateCount++;
                    break;
                }
            }
        }
        BusinessRecords::Node* currentNode = businessRecords->getFirstNode();
        while (currentNode != NULL)
        {
            int transactionID =
                currentNode->businessRecord.getTransactionID();
            bool alreadyCompared = false;
            BusinessRecords::Node* previousNode = businessRecords->getFirstNode();
            while (previousNode != currentNode)
            {
                if (previousNode->businessRecord.getTransactionID() == transactionID)
                {
                    alreadyCompared = true;
                    break;
                }
                previousNode = previousNode->next;
            }
            if (!alreadyCompared)
            {
                int totalCopies = 0;
                BusinessRecords::Node* searchNode = businessRecords->getFirstNode();
                while (searchNode != NULL)
                {
                    if (searchNode->businessRecord.getTransactionID() == transactionID)
                    {
                        totalCopies++;
                    }
                    searchNode = searchNode->next;
                }
                if (totalCopies > 1)
                {
                    reportData.duplicateCount += totalCopies - 1;
                }
            }
            currentNode = currentNode->next;
        }
        for (int i = 0; i < bankRecords->getTotalTransactions(); i++)
        {
            BankTransaction bankRecord = bankRecords->getRecordAtPosition(i);
            int transactionID = bankRecord.getTransactionID();
            bool alreadyCompared = false;
            for (int j = 0; j < i; j++)
            {
                if (bankRecords->getRecordAtPosition(j).getTransactionID() == transactionID)
                {
                    alreadyCompared = true;
                    break;
                }
            }
            if (alreadyCompared)
            {
                continue;
            }
            int foundPosition = businessRecords->findTransaction(transactionID);
            if (foundPosition == -1)
            {
                reportData.missingFromBusiness++;
            }
            else
            {
                BusinessTransaction businessRecord = businessRecords->getRecordAtPosition(foundPosition);

                if (bankRecord.getTransactionAmount() == businessRecord.getTransactionAmount())
                {
                    reportData.matchedCount++;
                }
                else
                    reportData.mismatchedCount++;
            }
        }
        BusinessRecords::Node* currentBusinessNode = businessRecords->getFirstNode();
        while (currentBusinessNode != NULL)
        {
            int transactionID = currentBusinessNode->businessRecord.getTransactionID();
            bool alreadyCompared = false;
            BusinessRecords::Node* previousNode = businessRecords->getFirstNode();
            while (previousNode != currentBusinessNode)
            {
                if (previousNode->businessRecord.getTransactionID()== transactionID)
                {
                    alreadyCompared = true;
                    break;
                }
                previousNode = previousNode->next;
            }
            if (!alreadyCompared)
            {
                if (bankRecords->findTransaction(transactionID) == -1)
                {
                    reportData.missingFromBank++;
                }
            }
            currentBusinessNode = currentBusinessNode->next;
        }
        return reportData;
    }
};
class Report
{
private:
    ReportSummary reportData;
public:
    Report()
    { }
    void showReport(ReportSummary data)
    {
        reportData = data;
        cout << "\n========== RECONCILIATION REPORT ==========\n";
        cout << "Matched Transactions: " << reportData.matchedCount << endl;
        cout << "Mismatched Transactions: " << reportData.mismatchedCount << endl;
        cout << "Missing from Business Records: " << reportData.missingFromBusiness << endl;
        cout << "Missing from Bank Records: " << reportData.missingFromBank << endl;
        cout << "Duplicate Entries: " << reportData.duplicateCount << endl;
        cout << "===========================================\n";
    }
    void saveReportToFile()
    {
        ofstream file("ReconciliationReport.txt");
        if (!file)
        {
            cout << "Unable to save report.\n";
            return;
        }
        file << "========== RECONCILIATION REPORT ==========\n";
        file << "Matched Transactions: " << reportData.matchedCount << endl;
        file << "Mismatched Transactions: " << reportData.mismatchedCount << endl;
        file << "Missing from Business Records: " << reportData.missingFromBusiness << endl;
        file << "Missing from Bank Records: "  << reportData.missingFromBank << endl;
        file << "Duplicate Entries: " << reportData.duplicateCount << endl;
        file << "===========================================\n";
        file.close();
        cout << "Report saved successfully.\n";
    }
};
int main()
{
    BankRecords bankRecords;
    BusinessRecords businessRecords;
    Reconciliation reconciliation(&bankRecords, &businessRecords);
    Report report;
    int menuChoice;
    do
    {
        cout << "\n========== RECOBANK SYSTEM ==========\n";
        cout << "1. Add Bank Transaction\n";
        cout << "2. Add Business Transaction\n";
        cout << "3. Show Bank Records\n";
        cout << "4. Show Business Records\n";
        cout << "5. Search Bank Transaction\n";
        cout << "6. Search Business Transaction\n";
        cout << "7. Delete Business Transaction\n";
        cout << "8. Compare Transactions\n";
        cout << "9. Save Bank Records\n";
        cout << "10. Save Business Records\n";
        cout << "11. Load Bank Records\n";
        cout << "12. Load Business Records\n";
        cout << "13. Save Reconciliation Report\n";
        cout << "0. Exit"<<endl;
        cout << "Enter your choice: "<<endl;
        cin >> menuChoice;
        int transactionID;
        double transactionAmount;
        string transactionName;
        switch (menuChoice)
        {
        case 1:
            cout << "Enter transaction ID: ";
            cin >> transactionID;
            cout << "Enter amount: ";
            cin >> transactionAmount;
            cout << "Enter description (one word): ";
            cin >> transactionName;
            bankRecords.addRecord(transactionID, transactionAmount, transactionName);
            break;
        case 2:
            cout << "Enter transaction ID: ";
            cin >> transactionID;
            cout << "Enter amount: ";
            cin >> transactionAmount;
            cout << "Enter description (one word): ";
            cin >> transactionName;
            businessRecords.addRecord(transactionID, transactionAmount, transactionName );
            break;
        case 3:
            bankRecords.showRecords();
            break;
        case 4:
            businessRecords.showRecords();
            break;
        case 5:
            cout << "Enter transaction ID to search: ";
            cin >> transactionID;
            if (bankRecords.findTransaction(transactionID) != -1)
            {
                cout << "Transaction found.\n";
                int foundPosition =
                    bankRecords.findTransaction(transactionID);
                BankTransaction record =
                    bankRecords.getRecordAtPosition(foundPosition);
                record.showRecord();
            }
            else
            {
                cout << "Transaction not found.\n";
            }
            break;
        case 6:
            cout << "Enter transaction ID to search: ";
            cin >> transactionID;
            if (businessRecords.findTransaction(transactionID) != -1)
            {
                cout << "Transaction found.\n";
                int foundPosition =
                    businessRecords.findTransaction(transactionID);
                BusinessTransaction record =
                    businessRecords.getRecordAtPosition(foundPosition);
                record.showRecord();
            }
            else
            {
                cout << "Transaction not found.\n";
            }
            break;
        case 7:
            cout << "Enter transaction ID to delete: ";
            cin >> transactionID;
            businessRecords.removeRecord(transactionID);
            break;
        case 8:
        { ReportSummary reportData =
                reconciliation.compareRecords();
            report.showReport(reportData);
            break; }
        case 9:
            bankRecords.saveRecords();
            break;
        case 10:
            businessRecords.saveRecords();
            break;
        case 11:
            bankRecords.loadRecords();
            break;
        case 12:
            businessRecords.loadRecords();
            break;
        case 13:
            report.saveReportToFile();
            break;
        case 0:
            cout << "Thank you for using RecoBank!"<<endl;
            break;
        default:
           cout << "Invalid choice. Please try again."<<endl;
        }
    } while (menuChoice != 0);
    return 0;
}
