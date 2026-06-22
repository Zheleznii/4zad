cmake_minimum_required(VERSION 3.10)
project(BankSystem)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(bank_system 
    main.cpp 
    Transaction.cpp 
    User.cpp 
    BankAccount.cpp
)