#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDebug>
#include <QFont>
#include <vector>

// --- Include All Architectural Layers ---
#include "DataAccess/datalinklayer.h"
#include "BusinessLogic/Models/User.h"
#include "BusinessLogic/Models/PostLikeEntry.h"
#include "BusinessLogic/UserManager.h"
#include "BusinessLogic/FeedManager.h"
#include "BusinessLogic/HistoryManager.h"
#include "BusinessLogic/LikeManager.h"
#include "QmlBridge.h"

using namespace std;

// --- Helper Function to Simplify Manager Initialization ---

void initializeManagers(
    DataLinkLayer& dal,
    UserManager& userManager,
    FeedManager& feedManager,
    HistoryManager& historyManager,
    LikeManager& likeManager
    )
{
    // --- 1. DATA LOADING (DAL Deserialization) ---
    qDebug() << "--- Phase 1: Loading Persistent Data ---";

    int maxUserID = 0;
    int maxPostID = 0;
    vector<User> loadedUsers = dal.loadAllUsers(maxUserID); // loadAllUsers(int& maxID)

    // FIX 1: Declare the DSA structures here to hold the loaded data
    DSA_Queue<Post> loadedPosts;
    DoublyLinkedList<PostLikeEntry> loadedLikes;

    // Load Posts (Populates the DSA Queue)
    dal.loadAllPosts(loadedPosts, maxPostID);
    feedManager.setNextPostID(maxPostID+1);

    // Load Likes (Populates the PostLikeEntry DLL)
    loadedLikes = dal.loadAllLikes(); // Load data into the declared variable


    // --- 2. DATA POPULATION (Passing Loaded Data to BLL) ---
    qDebug() << "--- Phase 2: Populating BLL ---";

    // FIX 2: Call the required initialization methods (assuming these are added to headers)
    userManager.initializeData(loadedUsers, maxUserID);
    feedManager.initializeData(loadedPosts);
    likeManager.initializeData(loadedLikes);


    // --- 3. DEPENDENCY INJECTION (Resolving Circular Dependencies) ---
    qDebug() << "--- Phase 3: Injecting Dependencies ---";

    // Inject DAL (Persistence) dependencies
    userManager.setDataLinkLayer(&dal);
    feedManager.setDataLinkLayer(&dal);

    // Inject BLL cross-dependencies
    userManager.setFeedManager(&feedManager);
    feedManager.setHistoryManager(&historyManager);
    feedManager.setLikeManager(&likeManager);
}


int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);
    QFont appFont("Noto Sans");
    appFont.setStyleHint(QFont::SansSerif);
    app.setFont(appFont);
    QQmlApplicationEngine engine;

    // --- 1. INITIALIZE ALL ARCHITECTURAL COMPONENTS ---

    // DAL
    DataLinkLayer dal;

    // BLL Managers (Created in the correct safe order)
    LikeManager likeManager; // 1. Needs no dependencies

    // FIX 3: UserManager only takes LikeManager* (The DAL pointer is set via setter)
    // NOTE: If your headers require DAL here, you must add a DAL pointer to the constructor.
    UserManager userManager(&likeManager);

    // FeedManager only takes UserManager*
    FeedManager feedManager(&userManager);

    // HistoryManager constructed with full dependencies
    HistoryManager historyManager(&feedManager, &userManager);

    // --- 2. EXECUTE DATA LOADING AND INJECTION (Setters used for remaining dependencies) ---

    // Set DAL dependency (Required for persistence triggers in UserManager, FeedManager)
    // NOTE: This must be done BEFORE data is loaded if persistence is triggered during load.
    userManager.setDataLinkLayer(&dal);

    // Set BLL cross-dependencies (The setters resolve circular links)
    userManager.setFeedManager(&feedManager);

    // Now load and populate data
    initializeManagers(dal, userManager, feedManager, historyManager, likeManager);


    // --- 3. QML BRIDGE & REGISTRATION ---
    QmlBridge bridge(&userManager, &feedManager, &historyManager);
    engine.rootContext()->setContextProperty("nexusBridge", &bridge);


    // --- 4. LAUNCH UI ---

   using namespace Qt::StringLiterals;   // add this if not already
    const QUrl url(u"qrc:/qt/qml/Lab_Mid_Project/Main.qml"_s);
    //QQmlApplicationEngine engine(url);



    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
                     &app, []() { QCoreApplication::exit(-1); },
                     Qt::QueuedConnection);
    engine.load(url);



    return app.exec();
}
