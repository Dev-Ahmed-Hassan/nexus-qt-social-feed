cmake_minimum_required(VERSION 3.16)

project(Lab_Mid_Project VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appLab_Mid_Project
    main.cpp
)
# Add the directories for our custom header files to the executable target
target_include_directories(appLab_Mid_Project
    PRIVATE 
    BusinessLogic/Models
    BusinessLogic/DSA
)
qt_add_qml_module(appLab_Mid_Project
    URI Lab_Mid_Project
    QML_FILES
        Main.qml
        SOURCES BusinessLogic/Models/Post.h
        SOURCES BusinessLogic/Models/User.h
        SOURCES BusinessLogic/Models/Comment.h
        SOURCES BusinessLogic/DSA/DoublyLinkedList.h
        SOURCES BusinessLogic/DSA/SetList.h
        SOURCES BusinessLogic/DSA/DSA_Queue.h
        SOURCES BusinessLogic/FeedManager.h
        SOURCES BusinessLogic/FeedManager.cpp
        SOURCES BusinessLogic/UserManager.h BusinessLogic/UserManager.cpp
        SOURCES BusinessLogic/HistoryManager.h
        SOURCES BusinessLogic/DSA/DSA_Stack.h
        SOURCES BusinessLogic/Models/PostLikeEntry.h
        SOURCES BusinessLogic/LikeManager.h
        SOURCES DataAccess/datalinklayer.h DataAccess/datalinklayer.cpp
        SOURCES BusinessLogic/HistoryManager.cpp
        SOURCES BusinessLogic/LikeManager.cpp
        SOURCES QmlBridge.h
        SOURCES QmlBridge.cpp
        QML_FILES QML/LoginPage.qml
        QML_FILES QML/FeedPage.qml
        QML_FILES QML/PostCard.qml
        QML_FILES QML/Comments.qml
        QML_FILES QML/ProfilePage.qml
        QML_FILES QML/FriendsPage.qml
        QML_FILES QML/NexusMark.qml
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appLab_Mid_Project PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appLab_Mid_Project
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appLab_Mid_Project
    PRIVATE Qt6::Quick
)

include(GNUInstallDirs)
install(TARGETS appLab_Mid_Project
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
