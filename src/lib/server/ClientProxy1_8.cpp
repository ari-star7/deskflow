/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2015 - 2021 Synergy App Ltd
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "base/Log.h"
#include "deskflow/KeyboardLayoutManager.h"
#include "deskflow/ProtocolUtil.h"

#include "ClientProxy1_8.h"

#include <cstdint>

namespace {

constexpr uint16_t kPhysicalKeySourcePlatformWindows = 1;

} // namespace

ClientProxy1_8::ClientProxy1_8(
    const std::string &name, deskflow::IStream *adoptedStream, Server *server, IEventQueue *events,
    bool enablePhysicalKeySideChannel
)
    : ClientProxy1_7(name, adoptedStream, server, events)
{
  setPhysicalKeySideChannelEnabled(enablePhysicalKeySideChannel);
  synchronizeLanguages();
}

void ClientProxy1_8::synchronizeLanguages() const
{
  deskflow::KeyboardLayoutManager layoutManager;
  auto localLayouts = layoutManager.getSerializedLocalLayouts();
  if (!localLayouts.empty()) {
    LOG_VERBOSE("send server languages to the client: %s", localLayouts.c_str());
    ProtocolUtil::writef(getStream(), kMsgDLanguageSynchronisation, &localLayouts);
  } else {
    LOG_ERR("failed to read server languages");
  }
}

void ClientProxy1_8::keyDown(KeyID key, KeyModifierMask mask, KeyButton button, const std::string &language)
{
  LOG(
      (CLOG_VERBOSE "send key down to \"%s\" id=%d, mask=0x%04x, button=0x%04x, layout=%s", getName().c_str(), key,
       mask, button, language.c_str())
  );
  if (physicalKeySideChannelEnabled()) {
    LOG_DEBUG(
        "raw-physical protocol send key-down-v18 mask=0x%04x button=0x%04x", static_cast<unsigned int>(mask),
        static_cast<unsigned int>(button)
    );
    ProtocolUtil::writef(getStream(), kMsgDPhysicalKeyDown, kPhysicalKeySourcePlatformWindows, mask, button);
  }
  ProtocolUtil::writef(getStream(), kMsgDKeyDownLang, key, mask, button, &language);
}
