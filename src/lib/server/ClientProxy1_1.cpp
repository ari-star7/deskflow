/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2012 - 2016 Synergy App Ltd
 * SPDX-FileCopyrightText: (C) 2002 Chris Schoeneman
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "server/ClientProxy1_1.h"

#include "base/Log.h"
#include "deskflow/ProtocolUtil.h"

#include <cstdint>

//
// ClientProxy1_1
//

namespace {

constexpr uint16_t kPhysicalKeySourcePlatformWindows = 1;

} // namespace

ClientProxy1_1::ClientProxy1_1(const std::string &name, deskflow::IStream *stream, IEventQueue *events)
    : ClientProxy1_0(name, stream, events)
{
  // do nothing
}

void ClientProxy1_1::setPhysicalKeySideChannelEnabled(bool enabled)
{
  m_physicalKeySideChannelEnabled = enabled;
}

bool ClientProxy1_1::physicalKeySideChannelEnabled() const
{
  return m_physicalKeySideChannelEnabled;
}

void ClientProxy1_1::keyDown(KeyID key, KeyModifierMask mask, KeyButton button, const std::string &)
{
  LOG_VERBOSE("send key down to \"%s\" id=%d, mask=0x%04x, button=0x%04x", getName().c_str(), key, mask, button);
  if (physicalKeySideChannelEnabled()) {
    LOG_DEBUG(
        "raw-physical protocol send key-down mask=0x%04x button=0x%04x", static_cast<unsigned int>(mask),
        static_cast<unsigned int>(button)
    );
    ProtocolUtil::writef(getStream(), kMsgDPhysicalKeyDown, kPhysicalKeySourcePlatformWindows, mask, button);
  }
  ProtocolUtil::writef(getStream(), kMsgDKeyDown, key, mask, button);
}

void ClientProxy1_1::keyRepeat(
    KeyID key, KeyModifierMask mask, int32_t count, KeyButton button, const std::string &lang
)
{
  LOG(
      (CLOG_VERBOSE "send key repeat to \"%s\" id=%d, mask=0x%04x, count=%d, "
                    "button=0x%04x, lang=\"%s\"",
       getName().c_str(), key, mask, count, button, lang.c_str())
  );
  if (physicalKeySideChannelEnabled()) {
    LOG_DEBUG(
        "raw-physical protocol send key-repeat mask=0x%04x count=%d button=0x%04x", static_cast<unsigned int>(mask),
        static_cast<int>(count), static_cast<unsigned int>(button)
    );
    ProtocolUtil::writef(getStream(), kMsgDPhysicalKeyRepeat, kPhysicalKeySourcePlatformWindows, mask, count, button);
  }
  ProtocolUtil::writef(getStream(), kMsgDKeyRepeat, key, mask, count, button, &lang);
}

void ClientProxy1_1::keyUp(KeyID key, KeyModifierMask mask, KeyButton button)
{
  LOG_VERBOSE("send key up to \"%s\" id=%d, mask=0x%04x, button=0x%04x", getName().c_str(), key, mask, button);
  if (physicalKeySideChannelEnabled()) {
    LOG_DEBUG(
        "raw-physical protocol send key-up mask=0x%04x button=0x%04x", static_cast<unsigned int>(mask),
        static_cast<unsigned int>(button)
    );
    ProtocolUtil::writef(getStream(), kMsgDPhysicalKeyUp, kPhysicalKeySourcePlatformWindows, mask, button);
  }
  ProtocolUtil::writef(getStream(), kMsgDKeyUp, key, mask, button);
}
