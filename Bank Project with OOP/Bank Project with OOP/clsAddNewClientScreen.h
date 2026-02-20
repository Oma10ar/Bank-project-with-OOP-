#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include <iomanip>

class clsAddNewClientScreen : protected clsScreen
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

    static void _ReadClientInfo(clsBankClient& Client)
    {
        cout << endl << setw(40) << left << "" << "Enter FirstName: ";
        Client.FirstName = clsInputValidate::ReadString();

        cout << endl << setw(40) << left << "" << "Enter LastName: ";
        Client.LastName = clsInputValidate::ReadString();

        cout << endl << setw(40) << left << "" << "Enter Email: ";
        Client.Email = clsInputValidate::ReadString();

        cout << endl << setw(40) << left << "" << "Enter Phone: ";
        Client.Phone = clsInputValidate::ReadString();

        cout << endl << setw(40) << left << "" << "Enter PinCode: ";
        Client.PinCode = clsInputValidate::ReadString();

        cout << endl << setw(40) << left << "" << "Enter Account Balance: ";
        Client.AccountBalance = clsInputValidate::ReadFloatNumber();
    }

public:

    static void ShowAddNewClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pAddNewClient))
        {
            return;// this will exit the function and it will not continue
        }

        _DrawScreenHeader("\t  Add New Client Screen");

        string AccountNumber = "";

        cout << endl << setw(40) << left << "" <<"Please Enter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();
        while (clsBankClient::IsClientExist(AccountNumber))
        {
            cout << endl << setw(40) << left << ""  << "Account Number Is Already Used, Choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);


        _ReadClientInfo(NewClient);

        clsBankClient::enSaveResults SaveResult;

        SaveResult = NewClient.Save();

        switch (SaveResult)
        {
        case  clsBankClient::enSaveResults::svSucceeded:
        {
            cout << endl << setw(40) << left << "" << "Account Addeded Successfully :-)\n";
            _PrintClient(NewClient);
            break;
        }
        case clsBankClient::enSaveResults::svFaildEmptyObject:
        {
            cout << endl << setw(40) << left << "" << "Error account was not saved because it's Empty";
            break;

        }
        case clsBankClient::enSaveResults::svFaildAccountNumberExists:
        {
            cout << endl << setw(40) << left << "" << "Error account was not saved because account number is used!\n";
            break;

        }
        }
    }



};

