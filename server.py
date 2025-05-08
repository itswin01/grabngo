import http.server
import socketserver
import os

PORT = 3000
DIRECTORY = os.path.dirname(os.path.abspath(__file__))

class MyHttpRequestHandler(http.server.SimpleHTTPRequestHandler):
    def do_GET(self):
        # If accessing the root URL, serve login.html instead of index.html
        if self.path == '/':
            self.path = '/login.html'
        # For direct requests to index.html, check if user is logged in (via query param for testing)
        elif self.path == '/index.html':
            # In a real app, you'd check for a session cookie
            # Here we're just checking for a logged_in query parameter
            if not self.headers.get('Referer') or 'login.html' not in self.headers.get('Referer'):
                # Redirect to login page if not coming from login.html
                self.send_response(302)
                self.send_header('Location', '/login.html')
                self.end_headers()
                return
        
        return http.server.SimpleHTTPRequestHandler.do_GET(self)

Handler = MyHttpRequestHandler
Handler.extensions_map.update({
    '.js': 'application/javascript',
})

with socketserver.TCPServer(("", PORT), Handler) as httpd:
    print(f"Serving at http://localhost:{PORT}")
    print(f"Default page is login.html")
    httpd.serve_forever()