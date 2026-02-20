#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsInputValidate.h"

class clsUpdateUserScreen :protected clsScreen

{
private:


    static void _ReadUserInfo(clsUser& User)
    {
        cout << endl << setw(40) << left << "" << "Enter FirstName: ";
        User.FirstName = clsInputValidate::ReadString();

        cout << endl << setw(40) << left << "" << "Enter LastName: ";
        User.LastName = clsInputValidate::ReadString();

        cout << endl << setw(40) << left << "" << "Enter Email: ";
        User.Email = clsInputValidate::ReadString();

        cout << endl << setw(40) << left << "" << "Enter Phone: ";
        User.Phone = clsInputValidate::ReadString();

        cout << endl << setw(40) << left << "" << "Enter Password: ";
        User.Password = clsInputValidate::ReadString();

        cout << endl << setw(40) << left << "" << "Enter Permission: ";
        User.Permissions = _ReadPermissionsToSet();
    }

    static void _PrintUser(clsUser User)
    {
        cout << endl << setw(40) << left << "" << "User Card:";
        cout << endl << setw(40) << left << "" << "___________________";
        cout << endl << setw(40) << left << "" << "FirstName   : " << User.FirstName;
        cout << endl << setw(40) << left << "" << "LastName    : " << User.LastName;
        cout << endl << setw(40) << left << "" << "Full Name   : " << User.FullName();
        cout << endl << setw(40) << left << "" << "Email       : " << User.Email;
        cout << endl << setw(40) << left << "" << "Phone       : " << User.Phone;
        cout << endl << setw(40) << left << "" << "User Name   : " << User.UserName;
        cout << endl << setw(40) << left << "" << "Password    : " << User.Password;
        cout << endl << setw(40) << left << "" << "Permissions : " << User.Permissions;
        cout << endl << setw(40) << left << "" << "___________________\n";

    }

    static int _ReadPermissionsToSet()
    {

        int Permissions = 0;
        char Answer = 'n';


        cout << endl << setw(40) << left << "" << "Do you want to give full access? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            return -1;
        }

        cout << endl << setw(40) << left << "" << "Do you want to give access to : \n ";

        cout << endl << setw(40) << left << "" << "Show Client List? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {


            Permissions += clsUser::enPermissions::pListClients;
        }

        cout << endl << setw(40) << left << "" << "Add New Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pAddNewClient;
        }

        cout << endl << setw(40) << left << "" << "Delete Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pDeleteClient;
        }

        cout << endl << setw(40) << left << "" << "Update Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pUpdateClients;
        }

        cout << endl << setw(40) << left << "" << "Find Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pFindClient;
        }

        cout << endl << setw(40) << left << "" << "Transactions? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pTranactions;
        }

        cout << endl << setw(40) << left << "" << "Manage Users? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pManageUsers;
        }

        return Permissions;

    }

public:

    static void ShowUpdateUserScreen()
    {

        _DrawScreenHeader("\tUpdate User Screen");

        string UserName = "";

        cout << endl << setw(40) << left << "" << "Please Enter User UserName: ";
        UserName = clsInputValidate::ReadString();

        while (!clsUser::IsUserExist(UserName))
        {
            cout << endl << setw(40) << left << "" << "Account number is not found, choose another one: ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser User1 = clsUser::Find(UserName);

        _PrintUser(User1);

        cout << endl << setw(40) << left << "" << "Are you sure you want to update this User y/n? ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {

            cout << endl << endl << setw(40) << left << "" << "Update User Info:";
            cout << endl << setw(40) << left << "" << "____________________\n";


            _ReadUserInfo(User1);

            clsUser::enSaveResults SaveResult;

            SaveResult = User1.Save();

            switch (SaveResult)
            {
            case  clsUser::enSaveResults::svSucceeded:
            {
                cout << endl << setw(40) << left << "" << "User Updated Successfully :-)\n";

                _PrintUser(User1);
                break;
            }
            case clsUser::enSaveResults::svFaildEmptyObject:
            {
                cout << endl << setw(40) << left << "" << "Error User was not saved because it's Empty";
                break;

            }

            }

        }

    }
};

