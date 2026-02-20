#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsFindClientScreen :protected clsScreen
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

    static void ShowFindClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pFindClient))
        {
            return;// this will exit the function and it will not continue
        }

        _DrawScreenHeader("\tFind Client Screen");

        string AccountNumber;
        cout << endl << setw(40) << left << "" << "Please Enter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << endl << setw(40) << left << "" << "Account number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);

        if (!Client1.IsEmpty())
        {
            cout << endl << setw(40) << left << "" << "Client Found :-)\n";
        }
        else
        {
            cout << endl << setw(40) << left << "" << "Client Was not Found :-(\n";
        }

        _PrintClient(Client1);

    }

};

