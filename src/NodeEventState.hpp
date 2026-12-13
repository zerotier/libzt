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

#ifndef ZTS_NODE_EVENT_STATE_HPP
#define ZTS_NODE_EVENT_STATE_HPP

namespace ZeroTier {

/*
 * ZT_Event values that change whether the node is online. They are mirrored as raw values so this
 * header stays testable without the core headers. NodeService.cpp static_asserts that they match
 * ZeroTierOne's ZT_Event, so a core enum change cannot silently drift.
 *
 * TRACE, USER_MESSAGE and REMOTE_TRACE are not state changes: the node is still online while they
 * are delivered. The old callback cleared the online flag for every event, so any trace message
 * made zts_node_is_online() report zero and zts_net_get_name() return ZTS_ERR_SERVICE.
 */
enum {
    NODE_EVENT_OFFLINE = 1,
    NODE_EVENT_ONLINE = 2,
    NODE_EVENT_DOWN = 3,
    NODE_EVENT_FATAL_ERROR_IDENTITY_COLLISION = 4
};

inline bool nodeIsOnlineAfterEvent(int event, bool currentlyOnline)
{
    if (event == NODE_EVENT_ONLINE) {
        return true;
    }
    if (event == NODE_EVENT_OFFLINE ||
        event == NODE_EVENT_DOWN ||
        event == NODE_EVENT_FATAL_ERROR_IDENTITY_COLLISION) {
        return false;
    }
    return currentlyOnline;
}

} // namespace ZeroTier

#endif
