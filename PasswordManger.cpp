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
bool PasswordManger::contains(const std::string& account_){
    //open the file in read only mode
    file_.open(file_name_, std::ios::in);
    
    std::string line_;

    //goes through each line of the file
    while (std::getline(file_, line_)) {
        //checks each line we on is the account name that we are looking for
        //since account names is the first thing the user input it would be 
        //the first thing we see when searching
        if (line_.find(account_) != std::string::npos){
            file_.close();
            return true;
        }
    }
    file_.close();
    return false;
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
      //open the file in read only mode
      std::ifstream file_(file_name_);

      //make sure the file is opened
      if(!file_.is_open()){
          std::cout << "There was an error opening the file.\n";
      }
  
      bool found_ = false;
      std::string line_;
  
      //Loops throught the file line by line 
      while(std::getline(file_, line_)){
          if(line_.find(account_) != std::string::npos){
              found_ = true;
              
              //locates the bars 
              size_t first_bar_ = line_.find('|');
              size_t second_bar_ = line_.find('|', first_bar_ + 1);
            
              //store the substring of username
              if(second_bar_ != std::string::npos){
                  setUsername(line_.substr( first_bar_ +2, second_bar_ - (first_bar_+2)));
                  std::cout << "The username for your " << account_ << " account is: "<< username_ << "." << std::endl;
              }
          }
      }
      if(!found_){
          std::cout << "There was no account with that name one file.\n";
      }
}


// /**
//  * @brief Function gets the password for an account
//  * 
//  * @param const string reference to the name of the account
//  * 
//  * @return string for the password
//  */
void PasswordManger::passwordGetter(const std::string& account_){
    //open the file in read only mode
    std::ifstream file_(file_name_);

    //make sure the file is opened
    if(!file_.is_open()){
        std::cout << "There was an error opening the file.\n";
    }

    bool found_ = false;
    std::string line_;

    //Loops throught the file line by line 
    while(std::getline(file_, line_)){
        if(line_.find(account_) != std::string::npos){
            found_ = true;
            
            //locates the bars 
            size_t second_bar_ = line_.find('|');
            second_bar_ = line_.find('|', second_bar_ + 1);

            //store the substring of password
            if(second_bar_ != std::string::npos){
                setPassword(line_.substr(second_bar_ + 2 ));
                std::cout << "The password for your " << account_ << " account is: "<< password_ << "." <<std::endl;
            }
        }
    }
    if(!found_){
        std::cout << "There was no account with that name one file.\n";
    }
}


// /**
//  * @brief Function gets the username and password for an account
//  * 
//  * @param const string reference to the name of the account
//  * 
//  * @return string of the username and password for the account
//  */
void PasswordManger::accountGetter(const std::string& account_){
    //open the file in read only mode
    std::ifstream file_(file_name_);

    //make sure the file is opened
    if(!file_.is_open()){
        std::cout << "There was an error opening the file.\n";
    }

    bool found_ = false;
    std::string line_;

    //Loops throught the file line by line 
    while(std::getline(file_, line_)){
        if(line_.find(account_) != std::string::npos){
            found_ = true;
            
              //locates the bars 
              size_t first_bar_ = line_.find('|');
              size_t second_bar_ = line_.find('|', first_bar_ + 1);

            //store the substring of username and password
            if(second_bar_ != std::string::npos){
                setUsername(line_.substr( first_bar_ +2, second_bar_ - (first_bar_+2)));
                setPassword(line_.substr(second_bar_ + 2 ));
                std::cout << "The password for your " << account_ << " account is: "<< "." <<username_
                << " and the password is: " << password_ << std::endl;
            }
        }
    }
    if(!found_){
        std::cout << "There was no account with that name one file\n";
    }
}