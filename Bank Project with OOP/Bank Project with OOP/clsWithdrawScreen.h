#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsWithdrawScreen : protected clsScreen
{
private:

    static void _PrintClient(clsBankClient Client)
    {
        cout << endl << setw(40) << left << "" << "Client Card : ";
        cout << endl << setw(40) << left << "" << "___________________";
        cout << endl << setw(40) << left << "" << "FirstName   : " << Client.FirstName;
        cout << endl << setw(40) << left << "" << "LastName    : " << Client.LastName;
        cout << endl << setw(40) << left << "" << "Full Name   : " << Client.FullName();
        cout << endl << setw(40) << left << "" << "Email       : " << Client.Email;
        cout << endl << setw(40) << left << "" << "Phone       : " << Client.Phone;
        cout << endl << setw(40) << left << "" << "Acc. Number : " << Client.AccountNumber();
        cout << endl << setw(40) << left << "" << "Password    : " << Client.PinCode;
        cout << endl << setw(40) << left << "" << "Balance     : " << Client.AccountBalance;
        cout << endl << setw(40) << left << "" << "___________________\n";


    }

    static string _ReadAccountNumber()
    {
        string AccountNumber = "";
        cout << endl << setw(40) << left << "" << "Please enter AccountNumber? ";
        cin >> AccountNumber;
        return AccountNumber;
    }

public:

    static void ShowWithdrawScreen()
    {
        _DrawScreenHeader("\t   Withdraw Screen");

        string AccountNumber = _ReadAccountNumber();


        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << endl << setw(40) << left << "" << "Client with [" << AccountNumber << "] does not exist.\n";
            AccountNumber = _ReadAccountNumber();
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        _PrintClient(Client1);


        double Amount = 0;
        cout << endl << setw(40) << left << "" << "Please enter Withdraw amount? ";
        Amount = clsInputValidate::ReadDblNumber();

        cout << endl << setw(40) << left << "" << "Are you sure you want to perform this transaction? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            if (Client1.Withdraw(Amount))
            {
                cout << endl << setw(40) << left << "" << "Amount Withdrew Successfully.\n";
                cout << endl << setw(40) << left << "" << "New Balance Is: " << Client1.AccountBalance;
            }
            else
            {
                cout << endl << setw(40) << left << "" << "Cannot withdraw, Insuffecient Balance!\n";
                cout << endl << setw(40) << left << "" << "Amout to withdraw is: " << Amount;
                cout << endl << setw(40) << left << "" << "Your Balance is: " << Client1.AccountBalance;

            }
        }
        else
        {
            cout << endl << setw(40) << left << "" << "Operation was cancelled.\n";
        }

    }

};

