#include <fstream>
#include <iostream>
#include <string>
#include <iterator>
#include "Encrypter.hpp"
#include "Decrypter.hpp"


#ifndef PASSWORDMANGER_H
#define PASSWORDMANGER_H

class PasswordManger{
    private:
        std::string account_;
        std::string username_;
        std::string password_;
        Encrypter encrypter_;
        Decrypter decrypter_;
        std::string file_name_ = "PasswordManger.txt";

    public:

        /**
         * @brief Defult constructor
         * @post make a file to store accout, username and passwords if there
         * isnt already made on the user local computer
         */
        PasswordManger();

        /**
         * @brief Function adds a new account and password if not there
         * 
         * @param const reference to the account 
         * @param const reference to the account username
         * @param const reference to the password for the account 
         * 
         * @return true of false if was able to add
         */
        bool addAccount(const std::string& account, const std::string& username, const std::string& password);

        /**
         * @breif Function is contains and could be used as a helper functio
         * 
         * @param const reference to the account 
         * @param const reference to the account username
         * @param const reference to the password for the account 
         * 
         * @return true or false if contains
         */
        bool contains(const std::string& account);

        /**
         * @brief Function removes the username and password
         * for an account that the user doesn't need
         * 
         * @param const reference to the account 
         * @param const reference to the account username
         * @param const reference to the password for the account 
         * 
         * @return true or false if successful
         */
        bool remove(const std::string& account);


        //SETTERS

        /**
         * 
         * @brief Function sets account_ to the one the user wants to find 
         * 
         * @param a const reference to the name of the account
         */
        void setAccountName(const std::string& account);

        /**
         * 
         * @brief Function sets usename_ to the one the user wants to find 
         * 
         * @param a const reference to the username
         */
        void setUsername(const std::string& username);

        /**
         * 
         * @brief Function sets password_ to the one the user wants to find 
         * 
         * @param a const reference to the password
         */
        void setPassword(const std::string& password);


        //GETTERS
        /**
         * @brief Function gets the username for an account
         * 
         * @param const string reference to the name of the account
         * 
         * @return string for the user
         */
        void userNameGetter(const std::string& account);

        /**
         * @brief Function gets the password for an account
         * 
         * @param const string reference to the name of the account
         * 
         * @return string for the password
         */
        void passwordGetter(const std::string& account);

        /**
         * @brief Function gets the username and password for an account
         * 
         * @param const string reference to the name of the account
         * 
         * @return string of the username and password for the account
         */
        void accountGetter(const std::string& account);


        //UPDATE

        /**
         * @brief Function updates the user name for an account
         * 
         * @param const string reference to the account name
         * @param const string reference to the updated username
         * 
         * @return true or false if user name was successfully updated
         */
        bool updateUserName(const std::string& account, const std::string& username);
        
        /**
         * @brief Function updates a password for an accout 
         * that is already on file
         * 
         * @param const string reference to a string for the account
         * @param const string reference to a string for the updated password
         * 
         * @return true or false if successful
         */
        bool updatePassword(const std::string& account, const std::string& password);
};
#endif
//#include "PasswordManger.cpp"