/*
 * Copyright (c)2013-2021 ZeroTier, Inc.
 *
 * Use of this software is governed by the Business Source License included
 * in the LICENSE.TXT file in the project's root directory.
 *
 * Change Date: 2026-01-01
 *
 * On the date above, in accordance with the Business Source License, use
 * of this software will be governed by version 2.0 of the Apache License.
 */
/****/

// Run with: clang++ -std=c++11 -Wall -Wextra -Werror
// test/NodeEventStateTest.cpp -o /path/to/test && /path/to/test
#include "../src/NodeEventState.hpp"

#include <cassert>

int main()
{
    using ZeroTier::nodeIsOnlineAfterEvent;

    // Only ONLINE may turn the flag on, regardless of the previous state.
    assert(nodeIsOnlineAfterEvent(ZeroTier::NODE_EVENT_ONLINE, false));
    assert(nodeIsOnlineAfterEvent(ZeroTier::NODE_EVENT_ONLINE, true));

    // OFFLINE, shutdown, and identity collision turn it off.
    assert(!nodeIsOnlineAfterEvent(ZeroTier::NODE_EVENT_OFFLINE, true));
    assert(!nodeIsOnlineAfterEvent(ZeroTier::NODE_EVENT_DOWN, true));
    assert(!nodeIsOnlineAfterEvent(ZeroTier::NODE_EVENT_FATAL_ERROR_IDENTITY_COLLISION, true));

    // UP and the diagnostic events (TRACE=5, USER_MESSAGE=6, REMOTE_TRACE=7) preserve the state.
    // USER_MESSAGE and TRACE are the regression: they used to clear it.
    const int diagnosticEvents[] = { 0, 5, 6, 7 };
    for (unsigned int i = 0; i < sizeof(diagnosticEvents) / sizeof(diagnosticEvents[0]); ++i) {
        assert(nodeIsOnlineAfterEvent(diagnosticEvents[i], true));
        assert(!nodeIsOnlineAfterEvent(diagnosticEvents[i], false));
    }

    return 0;
}
