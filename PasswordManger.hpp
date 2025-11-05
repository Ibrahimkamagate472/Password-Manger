#include <fstream>
#include <iostream>
#include <iterator>

#ifdef PASSWORDMANGER_H
#define PASSWORDMANGER_H

class PasswordManger{
    private:
        std::string account_;
        std::string username_;
        std::string password_;
        std::string fileName_;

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
        bool addAccount(const& account_, const& username_, const& password_);

        /**
         * @breif Function is contains and could be used as a helper functio
         * 
         * @param const reference to the account 
         * @param const reference to the account username
         * @param const reference to the password for the account 
         * 
         * @return true or false if contains
         */
        bool contains(const& account_, const& username_, const& password_)const;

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
        bool remove(const& account_, const& username_, const& password_);

        //SETTERS

        /**
         * 
         * @brief Function sets account_ to the one the user wants to find 
         * 
         */
        void setAccountNmae();

        /**
         * 
         * @brief Function sets usename_ to the one the user wants to find 
         * 
         */
        void setUsername();

        /**
         * 
         * @brief Function sets password_ to the one the user wants to find 
         * 
         */
        void setPassword();


        //GETTERS
        /**
         * @brief Function gets the username for an account
         * 
         * @param const string reference to the name of the account
         * 
         * @return string for the user
         */
        std::string userNameGetter(const& account_)const;

        /**
         * @brief Function gets the password for an account
         * 
         * @param const string reference to the name of the account
         * 
         * @return string for the password
         */
        std::string passwordGetter(const& account_)const;

        /**
         * @brief Function gets the username and password for an account
         * 
         * @param const string reference to the name of the account
         * 
         * @return string of the username and password for the account
         */
        std::string accountGetter(const& account_)const;



        //UPDATE

        /**
         * @brief Function updates the user name for an account
         * 
         * @param const string reference to the account name
         * @param const string reference to the updated username
         * 
         * @return true or false if user name was successfully updated
         */
        bool updateUserName(const& account_, const& username_);
        
        /**
         * @brief Function updates a password for an accout 
         * that is already on file
         * 
         * @param const string reference to a string for the account
         * @param const string reference to a string for the updated password
         * 
         * @return true or false if successful
         */
        bool updatePassword(const& account_, const& password_);
}
#endif
#include "PasswordManger.cpp";