db = db.getSiblingDB("uetxl_db");

db.createCollection("datasets");
db.createCollection("timetables");

db.datasets.createIndex({ updated_at: -1 });
db.datasets.createIndex({ name: 1 });
db.timetables.createIndex({ created_at: -1 });
db.timetables.createIndex({ dataset_id: 1 });

if (db.datasets.countDocuments() === 0) {
  db.datasets.insertOne({
    name: "Mẫu main.c (Seed)",
    description: "Dữ liệu mẫu khởi tạo sẵn cho UETXL",
    config: {
      day_num: 6,
      period_per_day: 4,
      teacher_same_period_penalty: 1000000,
      teacher_unavailable_penalty: 1000000,
      room_same_period_penalty: 1000000,
      room_unavailable_penalty: 1000000,
      course_wrong_room_penalty: 1000000
    },
    rooms: [
      { id: 1, name: "101-GD2", type: 1, student_cap: 120, unavailable_period_mask: 0 },
      { id: 2, name: "205-GD2", type: 1, student_cap: 80, unavailable_period_mask: 0 },
      { id: 6, name: "PM201-G2", type: 2, student_cap: 45, unavailable_period_mask: 0 },
      { id: 10, name: "SAN-BONG", type: 4, student_cap: 150, unavailable_period_mask: 0 }
    ],
    teachers: [
      { id: 1, name: "TS. Nguyen Van An", max_period_per_day: 2, unavailable_period_mask: 0 },
      { id: 2, name: "PGS.TS. Tran Thi Binh", max_period_per_day: 2, unavailable_period_mask: 0 },
      { id: 3, name: "ThS. Le Hoang Cuong", max_period_per_day: 3, unavailable_period_mask: 0 }
    ],
    courses: [
      { id: 2210, name: "INT2210", teacher_idx: 0, required_room_mask: 1, flags: 12, student_num: 60, unavailable_period_mask: 0 },
      { id: 2204, name: "INT2204", teacher_idx: 2, required_room_mask: 2, flags: 1, student_num: 45, unavailable_period_mask: 0 },
      { id: 1015, name: "PES1015", teacher_idx: 1, required_room_mask: 4, flags: 1, student_num: 100, unavailable_period_mask: 0 }
    ],
    cohorts: [
      { id: 1, name: "K68-CN1", student_num: 55, course_list: [0, 1, 2] }
    ],
    created_at: new Date().toISOString(),
    updated_at: new Date().toISOString()
  });
}