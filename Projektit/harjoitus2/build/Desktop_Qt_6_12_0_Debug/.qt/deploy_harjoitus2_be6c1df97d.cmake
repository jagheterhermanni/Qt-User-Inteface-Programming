include("/home/jagheterhermanni/Koulumateriaali/QT-ohjelmointi/Projektit/harjoitus2/build/Desktop_Qt_6_12_0_Debug/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/harjoitus2-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "/home/jagheterhermanni/Koulumateriaali/QT-ohjelmointi/Projektit/harjoitus2/build/Desktop_Qt_6_12_0_Debug/harjoitus2"
    GENERATE_QT_CONF
)
