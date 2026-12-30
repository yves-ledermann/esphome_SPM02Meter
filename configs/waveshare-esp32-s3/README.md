# Waveshare ESP32-S3-RS485-CAN

Liest zehn SPM02 und den Hauptzähler (Eastron SDM630-Modbus) an einem RS485-Bus mit 38400 Baud, 8N1.

- `powermeter-s3.yaml`: Hauptdatei, gehört mit dem Ordner `powermeter` nach `/config/esphome/`
- `powermeter/spm02.yaml`: Vorlage für einen SPM02
- `powermeter/sdm630.yaml`: Hauptzähler, in der Hauptdatei zuerst auskommentiert

In `secrets.yaml` nötig: `wifi_ssid`, `wifi_password`, `powermeter_api_key`, `powermeter_ota_password`,
`powermeter_ap_password`.
