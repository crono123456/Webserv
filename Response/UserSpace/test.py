#!/usr/bin/env python3

import os

# --- Your response content ---
body = "<html><body><h1>Hello Python CGI!</h1></body></html>\r"

# --- Prepare headers ---
content_length = len(body.encode('utf-8'))  # count bytes, not chars
content_type = "text/html"
status = "200 OK"  # or "404 Not Found", "500 Internal Server Error", etc.

# --- Print HTTP headers ---
print(f"Status: {status}\r")
print(f"Content-Type: {content_type}\r")
print("\r")

# --- Print body ---
print(body)
