#include "PasswordManger.hpp"


/**
 * @brief Defult constructor
 * @post make a file to store accout, username and passwords if there
 * isnt already made on the user local computer
 */
PasswordManger::PasswordManger(){
    //trys to open the file in read only mode
    file_.open(file_name_, std::ios::in);

    //if file is not there then create one
    if(!file_.is_open()){
        //creates the file and add labels if there is no file
        std::ofstream file_(file_name_);
        file_ << "Account | Username | Passwords";
    }
    //closes the file when done
    file_.close();
}

/**
 * @breif Function is contains and could be used as a helper functio
 * 
 * @param const reference to the account 
 * @param const reference to the account username
 * @param const reference to the password for the account 
 * 
 * @return true or false if contains
 */
bool PasswordManger::contains(const std::string& account_, const std::string& username_, const std::string& password_)const{
    return 0;
}
//SETTERS

/**
 * 
 * @brief Function sets account_ to the one the user wants to find 
 * 
 * @param const reference to the name of the account
 */
void PasswordManger::setAccountNane(const std::string& account){
    account_ = account;
}

/**
 * 
 * @brief Function sets usename_ to the one the user wants to find 
 * 
 * @param const reference to the username
 */
void PasswordManger::setUsername(const std::string& username){
    username_ = username;
}

/**
 * 
 * @brief Function sets password_ to the one the user wants to find 
 * 
 * @param const reference to the password
 */
void PasswordManger::setPassword(const std::string& password){
    password_ = password;
}


//GETTERS
/**
 * @brief Function gets the username for an account
 * 
 * @param const string reference to the name of the account
 * 
 * @return string for the user
 */
void PasswordManger::userNameGetter(const std::string& account_){
    //check if there is an account on file with that name
    if(!contains(account_, "", "")){
        std::cout << "There is no account saved under that name\n";
    }

    //open the file in read only mode
    file_.open(file_name_, std::ios::in);

    std::string name_;
    std::string line_;

    //goes through each line of the file
    while (std::getline(file_, line_)) {
        //checks each line we on is the account name that we are looking for
        //since account names is the first thing the user input it would be 
        //the first thing we see when searching
        if (line_.find(account_) != std::string::npos){

            //if found we use two itrs to locate the two bars
            //since what we looking for is in the middle 
            auto first_bar_ = std::find(line_.begin(), line_.end(), '|');
            auto second_bar_ = std::find(first_bar_ + 1, line_.end(), '|');

            //double check that we are not at the end
            if(first_bar_ != line_.end() && second_bar_ != line_.end()){

                //the begin of the username
                auto start_username_ = first_bar_ + 2;

                //go throught and add the username char by char until we reach the second bar
                while(start_username_ != second_bar_ -1){
                    name_  += *start_username_;
                    ++start_username_;
                }
            }  
        }
    }
    file_.close();
    std::cout << "The username that you are looking for is: " << name_ << std::endl;
}











// /**
//  * @brief Function gets the password for an account
//  * 
//  * @param const string reference to the name of the account
//  * 
//  * @return string for the password
//  */
// std::string PasswordManger::passwordGetter(const std::string& account_){
//     return "";

//}

// /**
//  * @brief Function gets the username and password for an account
//  * 
//  * @param const string reference to the name of the account
//  * 
//  * @return string of the username and password for the account
//  */
// std::string PasswordManger::accountGetter(const std::string& account_){
//     return "";
// }