# ft_irc

*This project has been created as part of the 42 curriculum by dancel, mrakipaj, asdiallo.*

---

## Description

**ft_irc** is an IRC (Internet Relay Chat) server implemented in C++98. IRC is a text-based communication protocol that allows real-time messaging, both public (channels) and private (direct messages).

This project implements a fully functional IRC server that can handle multiple clients simultaneously using non-blocking I/O and a single `poll()` call. The server is compatible with standard IRC clients such as `irssi` or `weechat`.

### Features

- Multi-client support without forking
- Non-blocking I/O with `poll()`
- Password-protected server connection
- Full authentication flow (`PASS`, `NICK`, `USER`)
- Channel management with operators and regular users
- Supported commands: `PASS`, `NICK`, `USER`, `JOIN`, `PART`, `PRIVMSG`, `KICK`, `INVITE`, `TOPIC`, `MODE`, `QUIT`
- Channel modes: `i` (invite-only), `t` (topic restricted), `k` (password), `l` (user limit), `o` (operator)
- File transfer support via DCC protocol
- Built-in bot with interactive commands and automatic moderation

---

## Instructions

### Requirements

- Linux or macOS
- `c++` compiler with C++98 support
- `make`

### Compilation

```bash
make
```

### Execution

```bash
./ircserv <port> <password>
```

- `port` : listening port (between 1024 and 65535)
- `password` : connection password required by IRC clients

### Example

```bash
./ircserv 6667 mypassword
```

### Connecting with a client

**With nc (testing):**
```bash
nc -C 127.0.0.1 6667
PASS mypassword
NICK yournick
USER youruser 0 * :Your Name
JOIN #channel
PRIVMSG #channel :Hello!
```

**With IRSSI (testing):**
```bash
$HOME/.local/bin/irssi
/connect 127.0.0.1 6667 123
/join channel
/msg nick "your message"
```

---

## Bot Commands
The server includes a built-in bot (RobotIRC) that responds to commands directly without needing to join a channel. Once connected and registered, simply type:

| Command | Description |
|---|---|
| `!bot` | Display all available bot commands |
| `!time` | Show the current server time |
| `!uptime` | Show how long the server has been running |
| `!roll [NdN]` | Roll d6 |
| `!8ball <question>` | Ask the magic 8-ball a question |
| `!weather <city>` | Get current weather for any city |
| `BOT----


### Bot moderation
The bot automatically monitors channel messages for inappropriate language. Offending users receive:
- **Warning 1/2** on first offense
- **Warning 2/2** on second offense  
- **Kick** from the channel on third offense

The list of banned words is loaded from `badwords.txt` in the server root directory and can be updated without recompiling.

---WEATHER <city>` | Get current weather for any city |

### Bot moderation
The bot automatically monitors channel messages for inappropriate language. Offending users receive:
- **Warning 1/2** on first offense
- **Warning 2/2** on second offense  
- **Kick** from the channel on third offense

The list of banned words is loaded from `badwords.txt` in the server root directory and can be updated without recompiling.

---


### Testing file transfer (DCC)


# Terminal 1
/set dcc_own_ip 127.0.0.1
/set dcc_port 5000

# Terminal 2
/set dcc_autoget on

# Terminal 1
/dcc send asya /home/dancel/Desktop/test_irc

Pour verifier avec bash : find ~ -name "test_irc"

### Stopping the server

```
Ctrl+C  or  Ctrl+\
```

---

## Resources

### References

- [RFC 1459 - Internet Relay Chat Protocol](https://tools.ietf.org/html/rfc1459)
- [RFC 2812 - IRC Client Protocol](https://tools.ietf.org/html/rfc2812)
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)
- [Socket programming - man pages](https://man7.org/linux/man-pages/man2/socket.2.html)
- [poll() - man page](https://man7.org/linux/man-pages/man2/poll.2.html)
- [Small IRC Server - ft_irc 42 Network (Ahmed Fatir)](https://medium.com/@afatir.ahmedfatir/small-irc-server-ft-irc-42-network-7cee848de6f9)

### AI Usage

AI was used during this project in the following ways:

- **Understanding concepts**: explaining socket programming fundamentals (socket, bind, listen, accept, poll, recv, send), TCP/IP protocol, and IRC protocol structure
- **IRC protocol clarification**: explaining IRC message format, numeric reply codes, and DCC file transfer protocol
