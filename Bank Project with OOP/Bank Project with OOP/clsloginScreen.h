#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>
#include "clsMainScreen.h"
#include "Global.h"

class clsLoginScreen :protected clsScreen
{

private:

  
    static  bool _Login()
    {
        bool LoginFaild = false;

        string Username, Password;
        short CountFalse = 0;

        do
        {


        
                if (LoginFaild)
                {
                    CountFalse++;

                    cout << endl << setw(40) << left << "" << "Invlaid Username/Password!";
                    cout << endl << setw(40) << left << "" << "You have " << (3 - CountFalse) << " Trials to login\n";

                        if (CountFalse == 3)
                        {
                            cout << endl << endl << setw(40) << left << "" << "You are locked after 3 faild trails";
                            return false;
                        }
                    

                }
                cout << endl << endl <<  setw(40) << left << "" << "Enter Username? ";
                cin >> Username;
                cout << setw(40) << left << "" << "Enter Password? ";
                cin >> Password;
               
            
            CurrentUser = clsUser::Find(Username, Password);

            LoginFaild = CurrentUser.IsEmpty();

        } while (LoginFaild);
        
        CurrentUser.RegisterLogIn();
        clsMainScreen::ShowMainMenue();
        return true;
    }

public:


    static bool ShowLoginScreen()
    {
        system("cls");
        _DrawScreenHeader("\t  Login Screen");
        _Login();
        return false;
    }

};

