add_executable(uin-edt
    src/seance.cpp
    src/Salle.cpp
    src/Groupe.cpp
)

target_include_directories(uin-edt PRIVATE include)

target_link_libraries(uin-edt PRIVATE
    uincampus_core
    uincampus_options
)
