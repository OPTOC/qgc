/****************************************************************************
 *
 * (c) 2009-2020 QGROUNDCONTROL PROJECT <http://www.qgroundcontrol.org>
 *
 * QGroundControl is licensed according to the terms in the file
 * COPYING.md in the root of the source code directory.
 *
 ****************************************************************************/

#pragma once

#include "SettingsGroup.h"

class SONARSettings : public SettingsGroup
{
    Q_OBJECT
public:
    SwarmSettings(QObject* parent = nullptr);
    DEFINE_SETTING_NAME_GROUP()

    DEFINE_SETTINGFACT(swarmServerConnectEnabled)
    DEFINE_SETTINGFACT(swarmServerHostAddress)
    DEFINE_SETTINGFACT(swarmServerPort)
    DEFINE_SETTINGFACT(swarmUsername)
    DEFINE_SETTINGFACT(swarmPassword)
    DEFINE_SETTINGFACT(swarmMountpoint)
    DEFINE_SETTINGFACT(swarmWhitelist)
    DEFINE_SETTINGFACT(swarmEnableVRS)
};
