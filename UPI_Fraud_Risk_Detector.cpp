#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

struct Transaction
{
    string receiverUPI;
    double amount;
    int newReceiver;
    int reportedReceiver;
    int hour;
    int transactions;
    int wrongPin;
    int riskScore;
};
int main()
{
    vector<Transaction> 
    history;
    int choice;
    ifstream inputFile("transactions.txt");

Transaction oldTransaction;

while (inputFile >> oldTransaction.receiverUPI
                 >> oldTransaction.amount
                 >> oldTransaction.newReceiver
                 >> oldTransaction.reportedReceiver
                 >> oldTransaction.hour
                 >> oldTransaction.transactions
                 >> oldTransaction.wrongPin
                 >> oldTransaction.riskScore)
{
    history.push_back(oldTransaction);
}

inputFile.close();

   while (true)
{
    cout << "====================================" << endl;
    cout << "       UPI FRAUD RISK DETECTOR      " << endl;
    cout << "====================================" << endl;

    cout << "\n1. Check Transaction Risk";
    cout << "\n2. View Transaction History";
    cout << "\n3. View Fraud Statistics";
    cout << "\n4. Exit";

    cout << "\n\nEnter your choice: ";

         int choice;
         cin >> choice;

        if (choice == 1)
         {
            string receiverUPI;
         double amount;
         int newReceiver;
         int reportedReceiver;
         int hour;
         int transactions;
         int wrongPin;

            cout << "\n--- TRANSACTION DETAILS ---" << endl;
             
            cout << "Enter receiver UPI ID: ";
            cin >> receiverUPI;

            cout << "Enter transaction amount: Rs. ";
            cin >> amount;

            cout << "Is this receiver previously reported? (1 = Yes, 0 = No): ";
             cin >> reportedReceiver;
             if (reportedReceiver != 0 && reportedReceiver != 1)
{
    cout << "Invalid input! Please enter only 0 or 1." << endl;
    continue;
}

            cout << "Is this a new receiver? (1 = Yes, 0 = No): ";
            cin >> newReceiver;
            if (newReceiver != 0 && newReceiver != 1)
{
    cout << "Invalid input! Please enter only 0 or 1." << endl;
    continue;
}

            cout << "Enter transaction hour (0-23): ";
            cin >> hour;
            if (hour < 0 || hour > 23)
{
    cout << "Invalid hour! Enter value between 0 and 23." << endl;
    continue;
}

            cout << "Number of transactions made today: ";
            cin >> transactions;

            cout << "Number of wrong PIN attempts: ";
            cin >> wrongPin;

            int riskScore = 0;

            cout << "\n--- RISK ANALYSIS ---" << endl;

            // Amount risk
            if (amount > 20000)
            {
                riskScore = riskScore + 20;
                cout << "- High transaction amount" << endl;
            }

            if (amount > 50000)
            {
                riskScore = riskScore + 15;
                cout << "- Very large transaction amount" << endl;
            }

            // New receiver risk
            if (newReceiver == 1)
            {
                riskScore = riskScore + 30;
                cout << "- Payment to a new receiver" << endl;
            }

            // Unusual time risk
            if (hour >= 0 && hour <= 5)
            {
                riskScore = riskScore + 15;
                cout << "- Transaction at unusual hours" << endl;
            }

            // Frequent transactions risk
            if (transactions > 5)
            {
                riskScore = riskScore + 15;
                cout << "- Multiple transactions in one day" << endl;
            }

            // Wrong PIN risk
            if (wrongPin >= 2)
            {
                riskScore = riskScore + 15;
                cout << "- Multiple incorrect PIN attempts" << endl;
            }
            if (riskScore > 100)
            {
             riskScore = 100;
           }
            cout << "\nRisk Score: "
                 << riskScore << "/100" << endl;

            // RISK LEVEL
            if (riskScore < 30)
            {
                cout << "Risk Level: LOW RISK" << endl;
            }
            else if (riskScore < 60)
            {
                cout << "Risk Level: MEDIUM RISK" << endl;
            }
            else
            {
                cout << "Risk Level: HIGH RISK" << endl;
            }

            // RECOMMENDATION
            cout << "\n--- RECOMMENDATION ---" << endl;

            if (riskScore < 30)
            {
                cout << "Transaction appears safe." << endl;
            }
            else if (riskScore < 60)
            {
                cout << "Please verify the receiver before proceeding."
                     << endl;
            }
            else
            {
                cout << "WARNING! Suspicious transaction detected."
                     << endl;

                cout << "Do not proceed without additional verification."
                     << endl;
            }

            // SAVE TRANSACTION IN HISTORY
            Transaction t;

            t.amount = amount;
            t.newReceiver = newReceiver;
            t.hour = hour;
            t.transactions = transactions;
            t.wrongPin = wrongPin;
            t.riskScore = riskScore;
            t.receiverUPI = receiverUPI;
            t.reportedReceiver = reportedReceiver;

            history.push_back(t);
            ofstream file("transactions.txt", ios::app);

file << t.receiverUPI << " "
     << t.amount << " "
     << t.newReceiver << " "
     << t.reportedReceiver << " "
     << t.hour << " "
     << t.transactions << " "
     << t.wrongPin << " "
     << t.riskScore << endl;

file.close();

            cout << "\nTransaction saved successfully!" << endl;
        }

        else if (choice == 2)
{
    cout << "\n===== TRANSACTION HISTORY =====" << endl;

    if (history.empty())
    {
        cout << "No transactions found." << endl;
    }
    else
    {
        for (int i = 0; i < history.size(); i++)
        {
            cout << "\nTransaction " << i + 1 << endl;
            cout << "Transaction ID: TXN"
             << 1001 + i << endl;
            cout << "Receiver UPI ID: "
          << history[i].receiverUPI << endl;
            cout << "Amount: Rs. " << history[i].amount << endl;
            cout << "Transaction Hour: " << history[i].hour << endl;
            cout << "Risk Score: " << history[i].riskScore << "/100" << endl;

            if (history[i].riskScore < 30)
                cout << "Risk Level: LOW RISK" << endl;
            else if (history[i].riskScore < 60)
                cout << "Risk Level: MEDIUM RISK" << endl;
            else
            cout << "Risk Level: HIGH RISK" << endl;
                    }
                }
             }
else if (choice == 3)
{
    cout << "\n===== FRAUD STATISTICS =====" << endl;

    if (history.empty())
    {
        cout << "No transactions available for analysis." << endl;
    }
    else
    {
        int lowRisk = 0;
        int mediumRisk = 0;
        int highRisk = 0;
        int totalRiskScore = 0;

        for (int i = 0; i < history.size(); i++)
        {
            totalRiskScore = totalRiskScore + history[i].riskScore;

            if (history[i].riskScore < 30)
            {
                lowRisk++;
            }
            else if (history[i].riskScore < 60)
            {
                mediumRisk++;
            }
            else
            {
                highRisk++;
            }
        }

        double averageRisk =
            (double)totalRiskScore / history.size();

        cout << "Total Transactions: "
             << history.size() << endl;

        cout << "Low Risk Transactions: "
             << lowRisk << endl;

        cout << "Medium Risk Transactions: "
             << mediumRisk << endl;

        cout << "High Risk Transactions: "
             << highRisk << endl;

        cout << "Average Risk Score: "
             << averageRisk << "/100" << endl;
    }
}
        else if (choice == 4)
        {
            cout << "\nThank you for using UPI Fraud Risk Detector!"
                 << endl;

            break;
        }
        else
        {
            cout << "\nInvalid choice. Please select 1-4." << endl;
        }
    }
    return 0;
}