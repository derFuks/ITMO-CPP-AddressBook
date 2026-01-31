cmake_minimum_required(VERSION 3.16)
project(ITMO_CPP_AddressBook)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(addressbook
  src/main.cpp
  src/Phone.cpp
  src/Person.cpp
  src/FamilyMember.cpp
  src/Colleague.cpp
  src/Classmate.cpp
  src/Teacher.cpp
  src/AddressBook.cpp
  src/ConsoleUI.cpp
)
