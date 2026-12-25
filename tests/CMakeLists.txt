find_package(Qt6 COMPONENTS QuickTest REQUIRED)

# Runs the tst_*.qml files against the agent's window; the requests come from the test, not from polkitd
add_executable(tst_dialog tst_dialog.cpp)
target_compile_definitions(tst_dialog PRIVATE QUICK_TEST_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(tst_dialog polkitagent Qt6::Qml Qt6::QuickTest)
add_test(NAME tst_dialog COMMAND tst_dialog)
set_tests_properties(tst_dialog PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
