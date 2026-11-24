#include "hal_st/middlewares/ble_middleware/TracingGattServerSt.hpp"
#include "ble_defs.h"

namespace hal
{
    TracingGattServerSt::TracingGattServerSt(hal::HciEventSource& hciEventSource, services::Tracer& tracer)
        : GattServerSt(hciEventSource)
        , tracer(tracer)
    {
        tracer.Trace() << "GattServerSt::GattServerSt()";
    }

    void TracingGattServerSt::AddService(services::GattServerService& service)
    {
        GattServerSt::AddService(service);
        tracer.Trace() << "GattServerSt::AddService [" << service.Handle() << "] " << service.Type();
    }

    services::GattServerCharacteristicOperations::UpdateStatus TracingGattServerSt::Update(const services::GattServerCharacteristicOperationsObserver& characteristic, infra::ConstByteRange data)
    {
        const auto status = GattServerSt::Update(characteristic, data);
        // auto trace = tracer.Trace();
        // trace << "GattServerSt::Update [" << characteristic.CharacteristicHandle() << "] L:" << data.size();
        // if (status == UpdateStatus::success)
        //     trace << " accepted";
        // else if (status == UpdateStatus::pending)
        //     trace << " waiting for TX pool";
        // else
        //     trace << " failed";
        return status;
    }

    void TracingGattServerSt::HciEvent(hci_event_pckt& event)
    {
        if (event.evt == HCI_VENDOR_SPECIFIC_DEBUG_EVT_CODE)
        {
            const auto& coreEvent = *reinterpret_cast<const evt_blecore_aci*>(event.data);
            if (coreEvent.ecode == ACI_GATT_TX_POOL_AVAILABLE_VSEVT_CODE)
            {
                const auto& poolEvent = *reinterpret_cast<const aci_gatt_tx_pool_available_event_rp0*>(coreEvent.data);
                // tracer.Trace() << "GattServerSt::TX pool available: " << poolEvent.Available_Buffers;
            }
        }

        GattServerSt::HciEvent(event);
    }

    void TracingGattServerSt::AddCharacteristic(services::GattServerCharacteristic& characteristic)
    {
        GattServerSt::AddCharacteristic(characteristic);
        tracer.Trace() << "GattServerSt::AddCharacteristic [" << characteristic.Handle() << "] " << characteristic.Type();
    }

    void TracingGattServerSt::AddCharacteristicDescriptor(const services::GattServerCharacteristic& characteristic, services::GattServerDescriptor& descriptor)
    {
        GattServerSt::AddCharacteristicDescriptor(characteristic, descriptor);

        tracer.Trace() << "GattServerSt::AddCharacteristicDescriptor [" << descriptor.Handle() << "] " << characteristic.Type();
    }

    void TracingGattServerSt::HandleGattAttributeModified(aci_gatt_attribute_modified_event_rp0& event)
    {
        // infra::ByteRange data{ event.Attr_Data, event.Attr_Data + event.Attr_Data_Length };
        // tracer.Trace() << "GattServerSt::HandleGattAttributeModified [" << event.Attr_Handle << "] L:" << event.Attr_Data_Length << " 0x" << infra::AsHex(data);

        GattServerSt::HandleGattAttributeModified(event);
    }

    void TracingGattServerSt::ReportError(tBleStatus status) const
    {
        if (status != BLE_STATUS_INSUFFICIENT_RESOURCES)
            tracer.Trace() << "GattServerSt::ReportError " << status;
    }
}
