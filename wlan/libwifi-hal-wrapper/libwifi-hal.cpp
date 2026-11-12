/*
 * SPDX-FileCopyrightText: 2024 The LineageOS Project
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#define LOG_TAG "libwifi-hal-wrapper"

#include <dlfcn.h>
#include <stdlib.h>
#include <unistd.h>

#include <log/log.h>

#include "wifi_hal_legacy.h"

#define WIFI_HAL_LIB_NAME "libwifi-hal-mtk.so"
#define WIFI_HAL_INIT_FUNC_NAME "init_wifi_vendor_hal_func_table"

#define SET_IF_NOT_NULL(fn_ptr, fln_ptr, member)  \
    do {                                          \
        if ((fln_ptr) && (fln_ptr)->member) {     \
            (fn_ptr)->member = (fln_ptr)->member; \
        }                                         \
    } while (0)

static void* lib_handle = nullptr;

extern "C" wifi_error wifi_stub_not_supported() {
    return WIFI_ERROR_NOT_SUPPORTED;
}

#define SET_BY_DLSYM(fn_ptr, member)                     \
    do {                                                 \
        void* _sym = dlsym(lib_handle, #member);          \
        (fn_ptr)->member = _sym                          \
            ? reinterpret_cast<decltype((fn_ptr)->member)>(_sym) \
            : reinterpret_cast<decltype((fn_ptr)->member)>(wifi_stub_not_supported); \
    } while (0)

wifi_error init_wifi_vendor_hal_func_table(wifi_hal_fn* fn) {
    wifi_error ret = WIFI_ERROR_NONE;

    lib_handle = dlopen(WIFI_HAL_LIB_NAME, RTLD_LAZY);
    if (!lib_handle) {
        ALOGE("Failed to open vendor library %s.", WIFI_HAL_LIB_NAME);
        return WIFI_ERROR_UNKNOWN;
    }

    SET_BY_DLSYM(fn, wifi_initialize);
    SET_BY_DLSYM(fn, wifi_wait_for_driver_ready);
    SET_BY_DLSYM(fn, wifi_cleanup);
    SET_BY_DLSYM(fn, wifi_event_loop);
    SET_BY_DLSYM(fn, wifi_get_error_info);
    SET_BY_DLSYM(fn, wifi_get_supported_feature_set);
    SET_BY_DLSYM(fn, wifi_get_concurrency_matrix);
    SET_BY_DLSYM(fn, wifi_set_scanning_mac_oui);
    SET_BY_DLSYM(fn, wifi_get_supported_channels);
    SET_BY_DLSYM(fn, wifi_is_epr_supported);
    SET_BY_DLSYM(fn, wifi_get_ifaces);
    SET_BY_DLSYM(fn, wifi_get_iface_name);
    SET_BY_DLSYM(fn, wifi_set_iface_event_handler);
    SET_BY_DLSYM(fn, wifi_reset_iface_event_handler);
    SET_BY_DLSYM(fn, wifi_start_gscan);
    SET_BY_DLSYM(fn, wifi_stop_gscan);
    SET_BY_DLSYM(fn, wifi_get_cached_gscan_results);
    SET_BY_DLSYM(fn, wifi_set_bssid_hotlist);
    SET_BY_DLSYM(fn, wifi_reset_bssid_hotlist);
    SET_BY_DLSYM(fn, wifi_set_significant_change_handler);
    SET_BY_DLSYM(fn, wifi_reset_significant_change_handler);
    SET_BY_DLSYM(fn, wifi_get_gscan_capabilities);
    SET_BY_DLSYM(fn, wifi_set_link_stats);
    SET_BY_DLSYM(fn, wifi_get_link_stats);
    SET_BY_DLSYM(fn, wifi_clear_link_stats);
    SET_BY_DLSYM(fn, wifi_get_valid_channels);
    SET_BY_DLSYM(fn, wifi_rtt_range_request);
#ifndef USE_PRE_U_QPR2_STRUCT
    SET_BY_DLSYM(fn, wifi_rtt_range_request_v3);
#ifndef USE_PRE_BAKLAVA_QPR0_STRUCT
    SET_BY_DLSYM(fn, wifi_rtt_range_request_v4);
#endif
#endif
    SET_BY_DLSYM(fn, wifi_rtt_range_cancel);
    SET_BY_DLSYM(fn, wifi_get_rtt_capabilities);
#ifndef USE_PRE_U_QPR2_STRUCT
    SET_BY_DLSYM(fn, wifi_get_rtt_capabilities_v3);
#ifndef USE_PRE_BAKLAVA_QPR0_STRUCT
    SET_BY_DLSYM(fn, wifi_get_rtt_capabilities_v4);
#endif
#endif
    SET_BY_DLSYM(fn, wifi_rtt_get_responder_info);
    SET_BY_DLSYM(fn, wifi_enable_responder);
    SET_BY_DLSYM(fn, wifi_disable_responder);
    SET_BY_DLSYM(fn, wifi_set_nodfs_flag);
    SET_BY_DLSYM(fn, wifi_start_logging);
    SET_BY_DLSYM(fn, wifi_set_epno_list);
    SET_BY_DLSYM(fn, wifi_reset_epno_list);
    SET_BY_DLSYM(fn, wifi_set_country_code);
    SET_BY_DLSYM(fn, wifi_get_firmware_memory_dump);
    SET_BY_DLSYM(fn, wifi_set_log_handler);
    SET_BY_DLSYM(fn, wifi_reset_log_handler);
    SET_BY_DLSYM(fn, wifi_set_alert_handler);
    SET_BY_DLSYM(fn, wifi_reset_alert_handler);
    SET_BY_DLSYM(fn, wifi_get_firmware_version);
    SET_BY_DLSYM(fn, wifi_get_ring_buffers_status);
    SET_BY_DLSYM(fn, wifi_get_logger_supported_feature_set);
    SET_BY_DLSYM(fn, wifi_get_ring_data);
    SET_BY_DLSYM(fn, wifi_enable_tdls);
    SET_BY_DLSYM(fn, wifi_disable_tdls);
    SET_BY_DLSYM(fn, wifi_get_tdls_status);
    SET_BY_DLSYM(fn, wifi_get_tdls_capabilities);
    SET_BY_DLSYM(fn, wifi_get_driver_version);
    SET_BY_DLSYM(fn, wifi_set_passpoint_list);
    SET_BY_DLSYM(fn, wifi_reset_passpoint_list);
    SET_BY_DLSYM(fn, wifi_set_lci);
    SET_BY_DLSYM(fn, wifi_set_lcr);
    SET_BY_DLSYM(fn, wifi_start_sending_offloaded_packet);
    SET_BY_DLSYM(fn, wifi_stop_sending_offloaded_packet);
    SET_BY_DLSYM(fn, wifi_start_rssi_monitoring);
    SET_BY_DLSYM(fn, wifi_stop_rssi_monitoring);
    SET_BY_DLSYM(fn, wifi_get_wake_reason_stats);
    SET_BY_DLSYM(fn, wifi_configure_nd_offload);
    SET_BY_DLSYM(fn, wifi_get_driver_memory_dump);
    SET_BY_DLSYM(fn, wifi_start_pkt_fate_monitoring);
    SET_BY_DLSYM(fn, wifi_get_tx_pkt_fates);
    SET_BY_DLSYM(fn, wifi_get_rx_pkt_fates);
    SET_BY_DLSYM(fn, wifi_nan_enable_request);
    SET_BY_DLSYM(fn, wifi_nan_disable_request);
    SET_BY_DLSYM(fn, wifi_nan_publish_request);
    SET_BY_DLSYM(fn, wifi_nan_publish_cancel_request);
    SET_BY_DLSYM(fn, wifi_nan_subscribe_request);
    SET_BY_DLSYM(fn, wifi_nan_subscribe_cancel_request);
    SET_BY_DLSYM(fn, wifi_nan_transmit_followup_request);
    SET_BY_DLSYM(fn, wifi_nan_stats_request);
    SET_BY_DLSYM(fn, wifi_nan_config_request);
    SET_BY_DLSYM(fn, wifi_nan_tca_request);
    SET_BY_DLSYM(fn, wifi_nan_beacon_sdf_payload_request);
    SET_BY_DLSYM(fn, wifi_nan_register_handler);
    SET_BY_DLSYM(fn, wifi_nan_get_version);
    SET_BY_DLSYM(fn, wifi_nan_get_capabilities);
    SET_BY_DLSYM(fn, wifi_nan_data_interface_create);
    SET_BY_DLSYM(fn, wifi_nan_data_interface_delete);
    SET_BY_DLSYM(fn, wifi_nan_data_request_initiator);
    SET_BY_DLSYM(fn, wifi_nan_data_indication_response);
    SET_BY_DLSYM(fn, wifi_nan_data_end);
    SET_BY_DLSYM(fn, wifi_get_packet_filter_capabilities);
    SET_BY_DLSYM(fn, wifi_set_packet_filter);
    SET_BY_DLSYM(fn, wifi_read_packet_filter);
    SET_BY_DLSYM(fn, wifi_get_roaming_capabilities);
    SET_BY_DLSYM(fn, wifi_enable_firmware_roaming);
    SET_BY_DLSYM(fn, wifi_configure_roaming);
    SET_BY_DLSYM(fn, wifi_select_tx_power_scenario);
    SET_BY_DLSYM(fn, wifi_reset_tx_power_scenario);
    SET_BY_DLSYM(fn, wifi_set_radio_mode_change_handler);
    SET_BY_DLSYM(fn, wifi_set_latency_mode);
    SET_BY_DLSYM(fn, wifi_set_thermal_mitigation_mode);
    SET_BY_DLSYM(fn, wifi_virtual_interface_create);
    SET_BY_DLSYM(fn, wifi_virtual_interface_delete);
    SET_BY_DLSYM(fn, wifi_map_dscp_access_category);
    SET_BY_DLSYM(fn, wifi_reset_dscp_mapping);
    SET_BY_DLSYM(fn, wifi_set_subsystem_restart_handler);
    SET_BY_DLSYM(fn, wifi_get_supported_iface_name);
    SET_BY_DLSYM(fn, wifi_early_initialize);
    SET_BY_DLSYM(fn, wifi_get_chip_feature_set);
    SET_BY_DLSYM(fn, wifi_multi_sta_set_primary_connection);
    SET_BY_DLSYM(fn, wifi_multi_sta_set_use_case);
    SET_BY_DLSYM(fn, wifi_set_coex_unsafe_channels);
    SET_BY_DLSYM(fn, wifi_set_voip_mode);
#ifndef USE_PRE_U_QPR2_STRUCT
    SET_BY_DLSYM(fn, wifi_twt_get_capabilities);
    SET_BY_DLSYM(fn, wifi_twt_register_events);
    SET_BY_DLSYM(fn, wifi_twt_session_setup);
    SET_BY_DLSYM(fn, wifi_twt_session_update);
    SET_BY_DLSYM(fn, wifi_twt_session_suspend);
    SET_BY_DLSYM(fn, wifi_twt_session_resume);
    SET_BY_DLSYM(fn, wifi_twt_session_teardown);
    SET_BY_DLSYM(fn, wifi_twt_session_get_stats);
#endif
    SET_BY_DLSYM(fn, wifi_twt_register_handler);
    SET_BY_DLSYM(fn, wifi_twt_get_capability);
    SET_BY_DLSYM(fn, wifi_twt_setup_request);
    SET_BY_DLSYM(fn, wifi_twt_teardown_request);
    SET_BY_DLSYM(fn, wifi_twt_info_frame_request);
    SET_BY_DLSYM(fn, wifi_twt_get_stats);
    SET_BY_DLSYM(fn, wifi_twt_clear_stats);
    SET_BY_DLSYM(fn, wifi_set_dtim_config);
    SET_BY_DLSYM(fn, wifi_get_usable_channels);
    SET_BY_DLSYM(fn, wifi_trigger_subsystem_restart);
    SET_BY_DLSYM(fn, wifi_set_indoor_state);
    SET_BY_DLSYM(fn, wifi_get_supported_radio_combinations_matrix);
    SET_BY_DLSYM(fn, wifi_nan_rtt_chre_enable_request);
    SET_BY_DLSYM(fn, wifi_nan_rtt_chre_disable_request);
    SET_BY_DLSYM(fn, wifi_chre_register_handler);
    SET_BY_DLSYM(fn, wifi_enable_tx_power_limits);
    SET_BY_DLSYM(fn, wifi_get_cached_scan_results);
    SET_BY_DLSYM(fn, wifi_get_chip_capabilities);
    SET_BY_DLSYM(fn, wifi_get_supported_iface_concurrency_matrix);
    SET_BY_DLSYM(fn, wifi_enable_sta_channel_for_peer_network);
    SET_BY_DLSYM(fn, wifi_nan_suspend_request);
    SET_BY_DLSYM(fn, wifi_nan_resume_request);
    SET_BY_DLSYM(fn, wifi_nan_pairing_request);
    SET_BY_DLSYM(fn, wifi_nan_pairing_indication_response);
    SET_BY_DLSYM(fn, wifi_nan_bootstrapping_request);
    SET_BY_DLSYM(fn, wifi_nan_bootstrapping_indication_response);
    SET_BY_DLSYM(fn, wifi_set_scan_mode);
    SET_BY_DLSYM(fn, wifi_nan_pairing_end);
    SET_BY_DLSYM(fn, wifi_set_mlo_mode);
#ifndef USE_PRE_U_QPR2_STRUCT
    SET_BY_DLSYM(fn, wifi_virtual_interface_create_with_vendor_data);
#endif

    return ret;
}
