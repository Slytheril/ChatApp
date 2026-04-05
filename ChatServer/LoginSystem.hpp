#pragma once
#include <iostream>
#include <vector>
#include "ISingleton.hpp"

class LoginSystem: INHERIT(LoginSystem)
{
    IMPLEMENT(LoginSystem)
    private:
        typedef struct st_UserInfor
        {
            std::string m_sUser;
            std::string m_sPassword;
        } st_UserInfor;
        std::vector<st_UserInfor> m_astUserInfor;
    public:
        bool Login( std::string p_sUser, std::string p_sPassword );
        bool Register( std::string p_sUser, std::string p_sPassword );
        bool CheckUser( std::string p_sUser );
};