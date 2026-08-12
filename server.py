from http.server import SimpleHTTPRequestHandler, HTTPServer
import json


class MazeHandler(SimpleHTTPRequestHandler):

    def do_POST(self):

        if self.path == "/command":

            length = int(self.headers.get("Content-Length", 0))

            data = self.rfile.read(length)

            try:
                command = json.loads(data.decode("utf-8"))

                with open("command.json", "w") as file:
                    json.dump(command, file)

                self.send_response(200)
                self.send_header("Content-Type", "application/json")
                self.send_header("Access-Control-Allow-Origin", "*")
                self.end_headers()

                self.wfile.write(
                    b'{"status":"ok"}'
                )

            except Exception as error:

                self.send_response(400)
                self.end_headers()

                self.wfile.write(
                    str(error).encode()
                )

        else:
            self.send_response(404)
            self.end_headers()


server = HTTPServer(
    ("localhost", 8000),
    MazeHandler
)

print("MazeMouse server running at:")
print("http://localhost:8000/visualizer/")

server.serve_forever()