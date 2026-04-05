#include "LoginSystem.hpp"

bool LoginSystem::Login( std::string p_sUser, std::string p_sPassword )
{
    for( auto element: m_astUserInfor )
    {
        if( (p_sUser == element.m_sUser) && (p_sPassword == element.m_sPassword) )
        {
            return true;
        }
    }
    return false;
}

bool LoginSystem::Register( std::string p_sUser, std::string p_sPassword )
{
    std::cout << "Register - p_sUser: " <<  p_sUser << ", p_sPassword: " << p_sPassword <<"\n";
    for( auto element: m_astUserInfor )
    {
        if( (p_sUser == element.m_sUser) && (p_sPassword == element.m_sPassword) )
        {
            return true;
        }
    }
    st_UserInfor l_stNewUser = {p_sUser, p_sPassword};
    m_astUserInfor.push_back(l_stNewUser);
    return true;
}

bool LoginSystem::CheckUser( std::string p_sUser )
{
    std::cout << "CheckUser - p_sUser: " << p_sUser << "\n";
    for( auto element: m_astUserInfor )
    {
        std::cout << "CheckUser - element.m_sUser: " <<  element.m_sUser << "\n";
        if( p_sUser == element.m_sUser )
        {
            return true;
        }
    }
    return false;
}

void LoginSystem::Init()
{
    // m_astUserInfor.clear();
}
