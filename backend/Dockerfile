FROM ubuntu:22.04 AS builder

# Install build dependencies
RUN apt-get update && apt-get install -y \
    g++ \
    make \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .

# Build the release binary
RUN make release

# Runtime stage
FROM ubuntu:22.04

# Create app directory
WORKDIR /app

# Copy only the compiled binary from the builder
COPY --from=builder /app/bin/pathfinding_server ./server

# Expose the API port
EXPOSE 8080

# Run the server
CMD ["./server"]
