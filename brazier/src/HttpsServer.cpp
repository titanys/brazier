/*
 * Copyright (c) 2026 Kirill Sergeev, Nikolay Sugonyako, Andrey Agarkov, Gleb Safyannikov
 * SPDX-License-Identifier: LGPL-3.0-or-later
 *
 * This file is part of brazier.
 *
 * brazier is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * brazier is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with brazier; if not, see <https://www.gnu.org/licenses/>.
 */

#include "../include/brazier/HttpsServer.hpp"

brazier::HttpsServer::HttpsServer(
    const std::string& host,
    unsigned short port
)
    : HttpServer(host, port, false)
{
}

brazier::HttpsServer::HttpsServer(
    const std::string& host,
    unsigned short port,
    const TlsConfig& tls
)
    : HttpServer(host, port, false),
    tls_(tls),
    tls_config_from_user_(true)
{
}

brazier::HttpServer::HttpServer(const std::string& host,unsigned short port,Router routes)
    : HttpServer(host, port, false){setRouter(std::move(routes));}

brazier::HttpsServer::HttpsServer(
    const std::string& host,
    unsigned short port,
    Router routes,
    const TlsConfig& tls
)
    : HttpServer(host, port, false),
    tls_(tls),
    tls_config_from_user_(true)
{
    setRouter(std::move(routes));
}



void brazier::HttpsServer::setTlsConfig(const TlsConfig& tls) {
    tls_ = tls;
    tls_config_from_user_ = true;
}

//bool brazier::HttpsServer::initialize() {}

//void brazier::HttpServer::run() {}

//void brazier::HttpServer::stop() {}
    


void brazier::HttpsServer::release_connection() {
    if (connection_count_.fetch_sub(1, std::memory_order_acq_rel) == 1) {
        std::lock_guard<std::mutex> lock(shutdown_mutex_);
        shutdown_cv_.notify_all();
    }
}