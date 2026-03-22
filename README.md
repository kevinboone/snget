# snget 

v0.1a  
March 21, 2026

## What is this?

`snget` is a file fetcher for "small net" protocols, for Linux.  It works a
little like `curl` or `wget`. `snget` currently supports Gemini, Spartan,
Nightfall Express, Gopher, and Finger. It handles redirections in those protocols
that support them.

## Usage

    snget [-o output-file] {URI}

For example:

    snget gemini://larsthebear.me/contact.gmi 

Without the `-o` switch, output is to `stdout`. `snget` won't write what it
thinks is non-text data to a terminal.

The 'scheme' part of the URI indicates the protocol to use, in the usual
way. There is no default: the URI must give the scheme. Schemes currently
accepted are `gemini://`, `gopher://`, `nex://`, `finger://`, and `spartan://`.

The meaning of the 'path' component of the URI depends on the protocol -- see
the Protocol Notes section below for more details.
 
## Building and installation

You'll need the OpenSSL development headers. On Debian-like systems you should be
able to do:

    $sudo apt install libssl-dev

Other than that, it's the usuable:

    $ make
    $ sudo make install

## Protocol notes

### Gemini

`snget` does not verify the server's TLS certificates in any way. So long as there
is a certificate, it will be happy. 

### Gopher

The `path` part of the URI is  handed to the Gopher server unmodified. Some
Gopher clients use URIs that include additional codes that control the client
behaviour; `snget` will not interpret these codes correctly, and will just pass
them to the server.

If the response from the server ends with the traditional period on a line
of its own, that line is _included_ in the response.

### Finger

The `path` part of the URL is used as the finger username, after removing the
leading `/` if there is one. If there is no path, or just a `/`, the finger
server _might_ respond with a list of usernames. Or it might not -- this is
a security hazard, after all.

## Limitations

`snget` only supports three levels of redirection. After that it gives up,
and shows an error message.

snget buffers the whole response from the server in memory. It won't be
suitable for very large documents.

With protocols that do not indicate the document
contents, `snget` makes a guess whether it's text, and can be written to a
terminal. The guess won't always be correct.

`snget` does not time out ongoing connection attempts or transfers, other than
as the operating system demands. If running `snget` in a script, it might be
worth wrapping the invocation in the `timeout` utility, to ensure that it
doesn't wait longer than necessary.

## Exit code

If `snget` manages to retrieve a file, the exit code will be zero. In
a failure, the exit code can be any of the usual Unix error codes
(ENOMEM, etc), or any of the program-specific error codes, whose values
start at 1000.

Neither nex nor Gopher specify particular error codes. If there's a problem,
it's reported in the response body. This means that the exit status will
be zero so long as `snget` can connect to the server, whether the
request is valid or not.

## Hints

Text formats that aren't pre-formatted to fit a terminal, like Gemtext,
need to be wrapped to be displayed nicely. If you want to read such
a document, rather than just downloading it, you can use the `fold`
utility, like this:

    $ snget spartan://larsthebear.me/atc110.gmi | fold -s -w 70 | less

If the files returned are not as you expect, consider increasing the logging
level to 2, using `-l 2`. This will reveal the length and MIME type
of the response. Of course, you could increase the logging level further, 
but the output will be hard to interpret without looking at it alongside
the source code. However, you'll see the actual data that is sent to the
server, which might sometimes be useful.




