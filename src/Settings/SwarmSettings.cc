/****************************************************************************
 *
 * (c) 2009-2020 QGROUNDCONTROL PROJECT <http://www.qgroundcontrol.org>
 *
 * QGroundControl is licensed according to the terms in the file
 * COPYING.md in the root of the source code directory.
 *
 ****************************************************************************/

#include "SwarmSettings.h"

#include <QQmlEngine>
#include <QtQml>

DECLARE_SETTINGGROUP(SONAR, "SONAR")
{
    qmlRegisterUncreatableType<SwarmSettings>("QGroundControl.SettingsManager", 1, 0, "SwarmSettings", "Reference only");
}

DECLARE_SETTINGSFACT(SwarmSettings, sonarServerConnectEnabled)
DECLARE_SETTINGSFACT(SwarmSettings, sonarServerHostAddress)
DECLARE_SETTINGSFACT(SwarmSettings, sonarServerPort)
DECLARE_SETTINGSFACT(SwarmSettings, sonarUsername)
DECLARE_SETTINGSFACT(SwarmSettings, sonarPassword)
DECLARE_SETTINGSFACT(SwarmSettings, sonarMountpoint)
DECLARE_SETTINGSFACT(SwarmSettings, sonarWhitelist)
DECLARE_SETTINGSFACT(SwarmSettings, sonarEnableVRS)
