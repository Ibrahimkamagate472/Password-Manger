#include "PasswordManger.hpp"
#include "Encrypter.hpp"





int main(){
    PasswordManger test = PasswordManger();
    test.addAccount("xbox1s", "ibby2fresh158", "sample");
    //test.passwordGetter("xbox");
    //test.remove("chase");


    std::cout << "hi";
    return 0;
}