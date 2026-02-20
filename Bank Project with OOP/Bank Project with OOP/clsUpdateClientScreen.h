#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsUpdateClientScreen :protected clsScreen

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

    static void ReadClientInfo(clsBankClient& Client)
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

    static void ShowUpdateClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pUpdateClients))
        {
            return;// this will exit the function and it will not continue
        }

        _DrawScreenHeader("\tUpdate Client Screen");

        string AccountNumber = "";

        cout << endl << setw(40) << left << "" << "Please Enter client Account Number: ";
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << endl << setw(40) << left << "" << "Account number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);

        _PrintClient(Client1);

        cout << endl << setw(40) << left << "" << "Are you sure you want to update this client y/n? ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {

            cout << endl << endl << setw(40) << left << "" << "Update Client Info:";
            cout << endl << setw(40) << left << "" << "____________________\n";


            ReadClientInfo(Client1);

            clsBankClient::enSaveResults SaveResult;

            SaveResult = Client1.Save();

            switch (SaveResult)
            {
            case  clsBankClient::enSaveResults::svSucceeded:
            {
                cout << endl << setw(40) << left << "" << "Account Updated Successfully :-)\n";

                _PrintClient(Client1);
                break;
            }
            case clsBankClient::enSaveResults::svFaildEmptyObject:
            {
                cout << endl << setw(40) << left << "" << "Error account was not saved because it's Empty";
                break;

            }

            }

        }

    }
};

