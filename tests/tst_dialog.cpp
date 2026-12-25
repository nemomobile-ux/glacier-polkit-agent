// SPDX-License-Identifier: BSD-3-Clause

// Before Qt, whose "signals" macro breaks the GIO headers
#include <gio/gio.h>

#include <QQmlContext>
#include <QQmlEngine>
#include <QtQuickTest>

#include <polkit-qt6-1/PolkitQt1/Agent/Session>
#include <polkit-qt6-1/PolkitQt1/Details>
#include <polkit-qt6-1/PolkitQt1/Identity>

#include <unistd.h>

#include "polkitinterface.h"

// Gives the QML tests the agent's interface and starts requests as polkitd would
class Setup : public QObject {
    Q_OBJECT

public:
    Q_INVOKABLE void request(const QStringList& userNames)
    {
        PolkitQt1::Identity::List identities;
        for (const QString& name : userNames) {
            identities.append(PolkitQt1::UnixUserIdentity(name));
        }
        m_completed = false;
        GSimpleAsyncResult* result = g_simple_async_result_new(nullptr, &Setup::resultReady, this, nullptr);
        m_interface->initiateAuthentication("org.nemomobile.test", "Authentication is needed to test", "",
            PolkitQt1::Details(), "cookie", identities, new PolkitQt1::Agent::AsyncResult(result));
    }

    // Whether the agent has given polkitd its answer to the last request
    Q_INVOKABLE bool completed()
    {
        return m_completed;
    }

    Q_INVOKABLE QString ownUser()
    {
        return PolkitQt1::UnixUserIdentity(getuid()).toString().remove("unix-user:");
    }

public slots:
    void qmlEngineAvailable(QQmlEngine* engine)
    {
        m_interface = new PolkitInterface(this);
        engine->rootContext()->setContextProperty("polkitInterface", m_interface);
        engine->rootContext()->setContextProperty("testHelper", this);
    }

private:
    static void resultReady(GObject*, GAsyncResult*, gpointer setup)
    {
        static_cast<Setup*>(setup)->m_completed = true;
    }

    PolkitInterface* m_interface = nullptr;
    bool m_completed = false;
};

QUICK_TEST_MAIN_WITH_SETUP(glacierpolkitagent, Setup)

#include "tst_dialog.moc"
