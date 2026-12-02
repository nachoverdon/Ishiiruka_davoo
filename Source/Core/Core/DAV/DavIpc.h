// Copyright 2026 Davoo / Ishiiruka_davoo Contributors
// Licensed under GPLv2+

#pragma once

#include <string>

#include "Common/CommonTypes.h"

namespace DAV
{

// Starts the loopback TCP JSON-Lines IPC server (`dav-ipc-v1`) on 127.0.0.1:<port>.
void StartServer(u16 port);

// Stops the IPC server thread and cleans up active input overrides.
void StopServer();

// Returns true when --dav-ipc was enabled and the server is active.
bool IsActive();

// Called at each VI frame boundary from Core::Callback_VideoCopiedToXFB.
void OnFrameEnd(bool video_update);

// Returns true when the video backend should capture/read back the current frame into memory.
bool WantFrameCache();

// Stores a rendered framebuffer snapshot (thread-safe) so IPC `screenshot` works while paused.
void StoreLastFrame(const u8* data, int width, int height, int stride, bool bgra);

// Appends a structured event (e.g., OSReport / OSPanic) returned by `get_events`.
void PushEvent(const std::string& type, const std::string& message);

// Sets / queries runtime Slippi server endpoint override (`--dav-slippi-server`).
void SetSlippiServerOverride(const std::string& url);
std::string GetSlippiServerOverride();

}  // namespace DAV
