#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsDeleteClientScreen :protected clsScreen
{

private:
    static void _PrintClient(clsBankClient Client)
    {
        cout << endl << setw(40) << left << "" << "Client Card:";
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

public:
    static void ShowDeleteClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pDeleteClient))
        {
            return;// this will exit the function and it will not continue
        }

        _DrawScreenHeader("\tDelete Client Screen");

        string AccountNumber = "";

        cout << endl << setw(40) << left << "" << "Please Enter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << endl << setw(40) << left << "" << "Account number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        _PrintClient(Client1);

        cout << endl << setw(40) << left << "" << "Are you sure you want to delete this client y/n? ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {


            if (Client1.Delete())
            {
                cout << endl << setw(40) << left << "" << "Client Deleted Successfully :-)\n";
                _PrintClient(Client1);
            }
            else
            {
                cout << endl << setw(40) << left << "" << "Error Client Was not Deleted\n";
            }
        }
    }

};

