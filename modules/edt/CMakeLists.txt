add_executable(uin-edt src/seance.cpp src/Salle.cpp)
target_include_directories(uin-edt PRIVATE include)
target_link_libraries(uin-edt PRIVATE uin::core uincampus_options)
