#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsUser.h"
#include "clsInputValidate.h"

class clsFindUserScreen :protected clsScreen
{

private:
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

public:

    static void ShowFindUserScreen()
    {

        _DrawScreenHeader("\t  Find User Screen");

        string UserName;
        cout << endl << setw(40) << left << "" << "Please Enter UserName: ";
        UserName = clsInputValidate::ReadString();
        while (!clsUser::IsUserExist(UserName))
        {
            cout << endl << setw(40) << left << "" << "User is not found, choose another one: ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser User1 = clsUser::Find(UserName);

        if (!User1.IsEmpty())
        {
            cout << endl << setw(40) << left << "" << "User Found :-)\n";
        }
        else
        {
            cout << endl << setw(40) << left << "" << "User Was not Found :-(\n";
        }

        _PrintUser(User1);

    }

};

