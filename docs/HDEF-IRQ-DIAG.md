# HDEF IRQ diagnostic RC1 (experimental, Acer only)

Use the original AppleALC layout 56, the working SimpleHDA and existing HAL, a backup/test EFI, and the diagnostic TGLDmic kext from the branch CI artifact. Retain -tgldmicadlsvc; add -tgldmicirqdiag. Verify HDEFIRQDiagnosticVersion=1.

```sh
ioreg -r -c TGLDmic -l -w0 | grep -E 'HDEFIRQ|Streaming|ServiceClients|PowerHold|BootState'
```

After audio and input validation, close audio settings and recording apps. Collect ioreg before and after a 30-second powermetrics sample, with the charger connected and boot/indexing settled. Remove the diagnostic boot arg and restore the original kext to roll back.

The rolling trace holds 32 samples of PCI command/PMCSR and HDA status; it reuses the existing 2s/10s timer. It does not acknowledge IRQs, alter PM, touch BAR4 or change audio capture. D0/memory decode/reset and BAR length checks reduce risk but cannot synchronize against AppleHDA's concurrent power transitions; snapshots are non-atomic. Invalid entries are not evidence of zero pending IRQs. Brief IRQs may escape sampling; INTSTS bits are not interrupt rates. PP fields are usable only when ppvalid=1. bcis/fifoe/dese are masks indexed by global stream descriptor. No new kernel ABI or HAL changes. No claim of fixing the interrupt storm.

Register references: Linux include/sound/hda_register.h and sound/soc/sof/intel/hda.h.
