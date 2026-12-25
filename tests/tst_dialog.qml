// SPDX-License-Identifier: BSD-3-Clause

import QtQuick
import QtTest

// The agent's window with requests from testHelper; items are found by what the user sees
Item {
    id: root

    property var dialog: null

    function findItem(item, matches) {
        if (matches(item)) {
            return item
        }
        for (let i = 0; i < item.children.length; i++) {
            const found = findItem(item.children[i], matches)
            if (found) {
                return found
            }
        }
        return null
    }

    function findText(text) {
        return findItem(dialog.contentItem, item => item.text === text && item.visible)
    }

    SignalSpy {
        id: closeSpy
        target: polkitInterface
        signalName: "closeAuthWindow"
    }

    TestCase {
        name: "PasswordPrompt"
        when: windowShown

        function initTestCase() {
            const component = Qt.createComponent(Qt.resolvedUrl("../qml/glacier-polkit-agent.qml"))
            verify(component.status === Component.Ready, component.errorString())
            root.dialog = component.createObject(root, { visible: true })
            verify(root.dialog !== null)
        }

        function cleanupTestCase() {
            root.dialog.destroy()
        }

        function test_namesTheAccount() {
            testHelper.request(["root"])
            tryVerify(() => root.findText("Password for root:") !== null, 2000, "the prompt names root")
        }

        function test_preselectsOwnAccount() {
            const own = testHelper.ownUser()
            testHelper.request(["nobody", own])
            tryVerify(() => root.findText("Password for " + own + ":") !== null, 2000, "the prompt names " + own)

            const userRow = root.findItem(root.dialog.contentItem, item => item.fixedWidth !== undefined)
            verify(userRow !== null, "a choice of accounts")
            verify(userRow.visible)
            compare(userRow.currentIndex, 1)

            userRow.currentIndex = 0
            tryVerify(() => root.findText("Password for nobody:") !== null, 2000, "the prompt follows the choice")
        }

        function test_acceptsShortPassword() {
            testHelper.request(["root"])
            const field = root.findItem(root.dialog.contentItem,
                item => item.echoMode === TextInput.Password)
            const accept = root.findText("Accept")
            verify(field !== null)
            verify(accept !== null)
            field.text = ""
            verify(!accept.enabled, "nothing typed")
            // keyClick() would type into the test window, not into the dialog
            field.text = "x"
            verify(accept.enabled, "a one-character password can be sent")
        }

        function test_cancelClosesDialog() {
            testHelper.request(["root"])
            const field = root.findItem(root.dialog.contentItem,
                item => item.echoMode === TextInput.Password)
            field.text = "typed"
            closeSpy.clear()
            // mouseClick() would click into the test window, not into the dialog
            root.findText("Cancel").clicked()
            compare(closeSpy.count, 1, "the window is closed")
            verify(testHelper.completed(), "polkitd has the answer")
            compare(field.text, "", "the typed password is gone")
        }
    }
}
