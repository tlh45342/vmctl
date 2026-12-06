# Direct machine management (0.0.9)

Use `vmctl --machine ox.ini status` or `vmctl --machine ox.ini stop`.
The client reads the supplied INI or searches ~/.vmmanager/machines for a bare filename.

```ini
[machine]
name=ox
architecture=t32
[management]
enabled=true
bind=127.0.0.1
port=7001
```

The emulator must be launched with a management-capable runner and --run.
The command port is separate from VNC. Localhost only; no authentication.
Do not expose the port remotely. STOP terminates the emulator, not an orderly guest shutdown.
START is not implemented. Unknown is not proof of a stopped VM.

## Protocol (experimental)

One TCP connection per request, ASCII newline-terminated commands and responses.
PING returns OK PONG; STATUS returns OK RUNNING <pid> <name>;
STOP <name> returns OK STOPPING. The client checks the reported name before STOP.
Exit codes: 0 acknowledged, 1 configuration/usage error, 2 unknown or unacknowledged.
Real runner integration is still under development.

The machine_config sources are a snapshot from T32 tools/machine-config; keep them synchronized when the configuration contract changes.
