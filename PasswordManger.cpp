#include "PasswordManger.hpp"



/**
 * @brief Defult constructor
 * @post make a file to store accout, username and passwords if there
 * isnt already made on the user local computer
 */
PasswordManger::PasswordManger(){
    //opens the file in read only mode
    std::ifstream file_(file_name_);

    //if file is not there then create one
    if(!file_.is_open()){
        file_.close();
        //creates the file and add labels if there is no file
        std::ofstream new_file_(file_name_);
        new_file_ << "Account | Username | Password" << std::endl;

        new_file_.close();
        //encrypts the file
        encrypter_.encryptFile(file_name_);
    }

    //closes the file when done
    file_.close();
}



//SETTERS

/**
 * 
 * @brief Function sets account_ to the one the user wants to find 
 * 
 * @param const reference to the name of the account
 */
void PasswordManger::setAccountName(const std::string& account){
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


//ADD/REMOVE/CONTAINS
/**
 * @brief Function adds a new account and password if not there
 * 
 * @param const reference to the account 
 * @param const reference to the account username
 * @param const reference to the password for the account 
 * 
 * @return true of false if was able to add
 */
bool PasswordManger::addAccount(const std::string& account, const std::string& username, const std::string& password){
    setAccountName(account);
    setUsername(username);
    setPassword(password);

    decrypter_.decrypterFile(file_name_);
    //checks and see if that account is already there
    if(contains(account_)){
        std::cout << "There is already an account on file for " << account_ << "." << std::endl;
        encrypter_.encryptFile(file_name_);
        return false;
    }

    std::ofstream file_(file_name_, std::ios::app);
    if(!file_.is_open()){
        std::cout << "There was an error opening the file." << std::endl;
        encrypter_.encryptFile(file_name_);
        return false;
    }

    //add it
    file_ << account_ << " | " << username_ << " | " << password_ << std::endl;

    std::cout << "The account was successfully added." << std::endl;

    file_.close();
    //encrypts it again
    encrypter_.encryptFile(file_name_);
    return true;
}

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
bool PasswordManger::remove(const std::string& account){
    setAccountName(account);

    //decrypt the file to be able to write
    decrypter_.decrypterFile(file_name_);
    std::ifstream file_(file_name_);
    if(!file_.is_open()){
        std::cout << "There was an error opening the file." << std::endl;
        return false;
    }

    //makes a temp file to add everything besides what we want to remove
    std::ofstream temp_file_("temp.txt");
    if(!temp_file_.is_open()){
        std::cout << "There was an error opening the file." << std::endl;
        return false;
    }

    std::string line;

    //goes through the file line by line
    while(getline(file_, line)){
        //if we find what we want to remove we skip adding it to the temp file 
        if(line.find(account_) != std::string::npos){
           continue;
        }else{
            temp_file_ << line << std::endl;
        }
    }

    file_.close();
    temp_file_.close();
    
    //delete the orginal
    std::remove(file_name_.c_str());
    //renames the name to the orgial file name
    std::rename("temp.txt", file_name_.c_str());

    encrypter_.encryptFile(file_name_);


    return true;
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
bool PasswordManger::contains(const std::string& account){
    setAccountName(account);

    //open the file in read only mode
    std::ifstream file_(file_name_);
    
    std::string line_;

    //goes through each line of the file
    while (std::getline(file_, line_)) {
        //checks each line we on is the account name that we are looking for
        //since account names is the first thing the user input it would be 
        //the first thing we see when searching
        if(line_.rfind(account_ + " | ", 0) == 0){
            file_.close();
            return true;
        }
    }


    file_.close();
    return false;
}



//GETTERS
/**
 * @brief Function gets the username for an account
 * 
 * @param const string reference to the name of the account
 * 
 * @return string for the user
 */
void PasswordManger::userNameGetter(const std::string& account){
    setAccountName(account);

    decrypter_.decrypterFile(file_name_);

    //open the file in read only mode
    std::ifstream file_(file_name_);

    //make sure the file is opened
    if(!file_.is_open()){
        std::cout << "There was an error opening the file." <<std::endl;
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
            if(second_bar_ != std::string::npos && found_){
                setUsername(line_.substr( first_bar_ +2, second_bar_ - (first_bar_+2)));
                std::cout << "The username for your " << account_ << " account is: "<< username_ << "." << std::endl;
            }
        }
    }
    if(!found_){
        std::cout << "There was no account with that name one file." << std::endl;
    }
    file_.close();
    encrypter_.encryptFile(file_name_);
}


/**
 * @brief Function gets the password for an account
 * 
 * @param const string reference to the name of the account
 * 
 * @return string for the password
 */
void PasswordManger::passwordGetter(const std::string& account){
    setAccountName(account);

    
    decrypter_.decrypterFile(file_name_);

    //open the file in read only mode
    std::ifstream file_(file_name_);
    //make sure the file is opened
    if(!file_.is_open()){
        std::cout << "There was an error opening the file." << std::endl;
    }

    std::string line_;
    bool found_ = false;

    //Loops throught the file line by line 
    while(std::getline(file_, line_)){
        if(line_.find(account_) != std::string::npos){
            found_ = true;
            //locates the bars
            size_t second_bar_ = line_.find('|');
            second_bar_ = line_.find('|', second_bar_ + 1);

            //store the substring of password
            if(second_bar_ != std::string::npos && found_){
                setPassword(line_.substr(second_bar_ + 2 ));
                std::cout << "The password for your " << account_ << " account is: "<< password_ << "." <<std::endl;
            }
        }
    }
    if(!found_){
        std::cout << "There was no account with that name one file.\n";
    }
    file_.close();
    encrypter_.encryptFile(file_name_);
}

// /**
//  * @brief Function gets the username and password for an account
//  * 
//  * @param const string reference to the name of the account
//  * 
//  * @return string of the username and password for the account
//  */
void PasswordManger::accountGetter(const std::string& account){
    setAccountName(account);
    
    decrypter_.decrypterFile(file_name_);

    //open the file in read only mode
    std::ifstream file_(file_name_);

    //make sure the file is opened
    if(!file_.is_open()){
        std::cout << "There was an error opening the file." << std::endl;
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
            if(second_bar_ != std::string::npos && found_){
                setUsername(line_.substr( first_bar_ +2, second_bar_ - (first_bar_+2)));
                setPassword(line_.substr(second_bar_ + 2 ));
                std::cout << "The password for your " << account_ << " account is: "<< " " <<username_
                << " and the password is: " << password_ << std::endl;
            }
        }
    }
    if(!found_){
        std::cout << "There was no account with that name one file" << std::endl;
    }
    encrypter_.encryptFile(file_name_);
    file_.close();
}


//UDPADTE

/**
 * @brief Function updates the user name for an account
 * 
 * @param const string reference to the account name
 * @param const string reference to the updated username
 * 
 * @return true or false if user name was successfully updated
 */
bool PasswordManger::updateUserName(const std::string& account, const std::string& username){
    setAccountName(account);
    setUsername(username);

    decrypter_.decrypterFile(file_name_);

    //open the file to be able to write 
    std::ifstream file_(file_name_);
    if(!file_.is_open()){
        std::cout << "There was an error opening the file." << std::endl;
        return false;
    }

    //create a temp file
    std::ofstream temp_file_("temp.txt");
    if(!temp_file_.is_open()){
        std::cout << "There was an error an file." << std::endl;
        return false;
    }

    bool found_ = false;
    std::string line_;

    //Loops throught the file line by line 
    while(std::getline(file_, line_)){
        if(line_.find(account_) !=std::string::npos){
            found_ = true;

            //find the bars
            size_t first_bar_ = line_.find('|');
            size_t second_bar_ = line_.find('|', first_bar_ + 1);

            if(first_bar_ != std::string::npos && second_bar_ != std::string::npos && found_){
                //stors the updated username in a string
                std::string updated_line = line_.substr(0, first_bar_ + 2) + username_ + " " + line_.substr(second_bar_);
                std::cout << "Your username for your" << account_ << " was successfully updated." << std::endl;
                
                //add that string to the temp file
                temp_file_ << updated_line << std::endl;
            }
        }else{
            //if we didn't find that account name in the file we copy the line to the temp file
            temp_file_ << line_ << std::endl;
        }

    }

    //if we didn't find the account we just delete the temp file
    if(!found_){
        std::cout << "There was no account with that name one file." <<std::endl;
        std::remove("temp.txt");
        return false;
    }

    file_.close();
    temp_file_.close();

    //delete the orginal
    std::remove(file_name_.c_str());
    //renames the name to the orgial file name
    std::rename("temp.txt", file_name_.c_str());


    encrypter_.encryptFile(file_name_);

    return true;
}

/**
 * @brief Function updates a password for an accout 
 * that is already on file
 * 
 * @param const string reference to a string for the account
 * @param const string reference to a string for the updated password
 * 
 * @return true or false if successful
 */
bool PasswordManger::updatePassword(const std::string& account, const std::string& password){
    setAccountName(account);
    setPassword(password);

    decrypter_.decrypterFile(file_name_);

    //open the file to be able to write 
    std::ifstream file_(file_name_);
    if(!file_.is_open()){
        std::cout << "There was an error opening the file.\n";
        return false;
    }

    //create a temp file
    std::ofstream temp_file_("temp.txt");
    if(!temp_file_.is_open()){
        std::cout << "There was an error an file.\n";
        return false;
    }

    bool found_ = false;
    std::string line_;

    //Loops throught the file line by line 
    while(std::getline(file_, line_)){
        if(line_.find(account_) !=std::string::npos){
            found_ = true;

            //find the bars
            size_t second_bar_ = line_.find('|');
            second_bar_ = line_.find('|', second_bar_ + 1);

            if(second_bar_ != std::string::npos && found_){
                //stors the updated username in a string
                std::string updated_line = line_.substr(0, second_bar_ + 1) + password_;
                std::cout << "Your password for your " << account_ << " was successfully updated\n";
                
                //add that string to the temp file
                temp_file_ << updated_line << std::endl;
            }
        }else{
            //if we didn't find that account name in the file we copy the line to the temp file
            temp_file_ << line_ << std::endl;
        }

    }

    //if we didn't find the account we just delete the temp file
    if(!found_){
        std::cout << "There was no account with that name one file\n";
        std::remove("temp.txt");
        return false;
    }

    file_.close();
    temp_file_.close();


    //delete the orginal
    std::remove(file_name_.c_str());
    //renames the name to the orgial file name
    std::rename("temp.txt", file_name_.c_str());


    encrypter_.encryptFile(file_name_);


    return true;
}