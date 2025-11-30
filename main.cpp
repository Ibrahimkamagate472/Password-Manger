// #include "PasswordManger.hpp"
// #include "Encrypter.hpp"





// int main(){
//     PasswordManger test = PasswordManger();
//     test.addAccount("xbox", "ibby2fresh158", "sample");
//     test.addAccount("apple", "ibby", "apple123");
//     test.addAccount("xbox", "ibby2fresh158", "sample");
//     // test.addAccount("sony", "ibbysony", "sony123");
//     // test.addAccount("amazon", "ibbyamazon", "amazon123");
//     // test.addAccount("youtube", "ibbyyoutube", "youtube123");
//     // test.passwordGetter("apple");
//     //std::cout<< test.remove("xbox");
//     //test.addAccount("youtube", "ibbyyoutube", "youtube123");


//     std::cout << "hi";
//     return 0;
// }

#include "PasswordManger.hpp"
#include <iostream>

int main() {

    std::cout << "Welcome to Password Manger.\n";
    PasswordManger pm;

    std::cout << "===== TEST 1: Add New Accounts =====\n";
    pm.addAccount("gmail", "ibby123", "passG1");
    pm.addAccount("xbox", "ibbyX", "passX1");
    pm.addAccount("steam", "ibbyS", "passS1");


    std::cout << "\n===== TEST 2: Duplicate Account =====\n";
    pm.addAccount("gmail", "newUser", "newPass"); // should fail

    std::cout << "\n===== TEST 3: Display Info =====\n";
    pm.userNameGetter("gmail");
    pm.passwordGetter("xbox");
    pm.accountGetter("steam");

    std::cout << "\n===== TEST 4: Update Info =====\n";
    pm.updateUserName("xbox", "updatedUserX");
    pm.updatePassword("steam", "updatedPassS");

    std::cout << "\n===== TEST 5: Confirm Updates =====\n";
    pm.accountGetter("xbox");
    pm.accountGetter("steam");

    std::cout << "\n===== TEST 6: Remove Account =====\n";
    pm.remove("gmail");
    pm.accountGetter("gmail"); // should print not found

    // std::cout << "\n===== TEST 7: Check Contains =====\n";
    // std::cout << std::boolalpha;
    // std::cout << "Contains xbox? " << pm.contains("xbox") << "\n";
    // std::cout << "Contains gmail? " << pm.contains("gmail") << "\n";

    std::cout << "\n===== ALL TESTS COMPLETE =====\n";
    return 0;
}
