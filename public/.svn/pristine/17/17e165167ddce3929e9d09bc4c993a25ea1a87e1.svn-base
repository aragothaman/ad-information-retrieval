"""
Copyright 2015, University of Freiburg.
Chair of Algorithms and Data Structures.
Hannah Bast <bast@cs.uni-freiburg.de>
"""

import time
import sys
import socket
import re

if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("Usage: python3 server.py <port>")
        exit(1)
    port = int(sys.argv[1])

    # Create socket.
    server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    server.bind((socket.gethostname(), port))
    server.listen(5)

    # Server loop.
    while True:
        print("\x1b[1mWait for request on port \"%d\" ...\x1b[0m" % port)
        (client, address) = server.accept()
        print("Client \"%s\" connected at time %s" % (address, time.ctime()))
        # Read request.
        request = client.recv(8192).decode("ascii")
        print("Request is: " + re.sub("\s", " ", request[:75]) + "...")
        # Check if request is of form GET /... HTTP...
        match = re.match("^GET /(.*) HTTP/1.1", request)
        content_type = "text/plain"
        if match:
            query = match.group(1)
            print("Argument of GET request is: " + query)
            # Check if query is of type "?q=..."
            if re.match("\?q=", query):
                content = "Thanks for your quÃ¤ry !"
            # Check if query is a file name.
            else:
                if re.search("/", query):
                    content = "Talk to the hand !"
                else:
                    try:
                        with open(query) as file:
                            content = file.read()
                            if query.endswith(".html"):
                                content_type = "text/html"
                            elif query.endswith(".css"):
                                content_type = "text/css"
                            elif query.endswith(".js"):
                                content_type = "application/javascript"
                    except:
                        content = ""
        # Send answer.
        if len(content) > 0:
            content_length = len(content)
            answer = "HTTP/1.1 200 OK\r\n" \
                     "Content-Length: %d\r\n" \
                     "Content-Type: %s\r\n" \
                     "Access-Control-Allow-Origin: http://stromboli.informatik.uni-freiburg.de:8082\r\n" \
                     "\r\n%s" % (content_length, content_type, content)
        else:
            answer = "HTTP/1.1 404 Not now, Honey\r\n"
        client.send(answer.encode("utf-8"))
        client.close()
