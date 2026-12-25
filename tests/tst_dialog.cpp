// SPDX-License-Identifier: BSD-3-Clause

#include <QQmlContext>
#include <QQmlEngine>
#include <QtQuickTest>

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
        m_interface->initiateAuthentication("org.nemomobile.test", "Authentication is needed to test", "",
            PolkitQt1::Details(), "cookie", identities, nullptr);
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
    PolkitInterface* m_interface = nullptr;
};

QUICK_TEST_MAIN_WITH_SETUP(glacierpolkitagent, Setup)

#include "tst_dialog.moc"
